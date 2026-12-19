// Finds class-member functions whose prototype lacks the implicit `this`: the declared integer/pointer parameters
// occupy x0..x(k-1), yet the body reads x(k) before writing it (a hidden leading argument). With "apply", sets those
// functions, and the PLT thunks with the same name and parameter count, to __thiscall so call sites decompile with
// the receiver. Writes one line per decision.
//   analyzeHeadless analysis/ghidra_project libMyGame -process libMyGame.so -noanalysis -scriptPath matching \
//     -postScript GhidraThiscallFix.java <out.tsv> [apply]
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.lang.Register;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.Namespace;
import ghidra.program.model.symbol.SymbolType;
import java.io.PrintWriter;
import java.util.*;

public class GhidraThiscallFix extends GhidraScript {
    private boolean readsBeforeWrite(Function f, String reg) {
        Listing listing = currentProgram.getListing();
        Register target = currentProgram.getRegister(reg);
        InstructionIterator it = listing.getInstructions(f.getBody(), true);
        int count = 0;
        while (it.hasNext() && count++ < 80) {
            Instruction ins = it.next();
            for (Object o : ins.getInputObjects()) {
                if (o instanceof Register && ((Register) o).getBaseRegister().equals(target.getBaseRegister())) return true;
            }
            for (Object o : ins.getResultObjects()) {
                if (o instanceof Register && ((Register) o).getBaseRegister().equals(target.getBaseRegister())) return false;
            }
            if (ins.getFlowType().isCall() || ins.getFlowType().isTerminal() || ins.getFlowType().isJump()) return false;
        }
        return false;
    }

    // Fraction of call sites (direct calls to `entry`) that write x(k) in the 8 instructions before the call.
    private double callSiteEvidence(Address entry, String reg, int[] sites) {
        Register target = currentProgram.getRegister(reg);
        Listing listing = currentProgram.getListing();
        int total = 0, set = 0;
        for (ghidra.program.model.symbol.Reference ref : getReferencesTo(entry)) {
            if (!ref.getReferenceType().isCall()) continue;
            Instruction call = listing.getInstructionAt(ref.getFromAddress());
            if (call == null) continue;
            total++;
            Instruction ins = call.getPrevious();
            for (int i = 0; i < 8 && ins != null; i++, ins = ins.getPrevious()) {
                if (ins.getFlowType().isCall() || ins.getFlowType().isJump() || ins.getFlowType().isTerminal()) break;
                boolean w = false;
                for (Object o : ins.getResultObjects())
                    if (o instanceof Register && ((Register) o).getBaseRegister().equals(target.getBaseRegister())) w = true;
                if (w) { set++; break; }
            }
        }
        sites[0] = total;
        return total == 0 ? 0 : (double) set / total;
    }

    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        boolean apply = args.length > 1 && args[1].equals("apply");
        PrintWriter out = new PrintWriter(args[0]);
        out.println("entry\tname\tparams\thidden_reg\tthunk");
        Map<String, Boolean> decided = new HashMap<>();
        List<Function> thunks = new ArrayList<>();
        int hidden = 0, applied = 0;
        Map<Address, List<Function>> thunksOf = new HashMap<>();
        for (Function t : currentProgram.getFunctionManager().getFunctions(true)) {
            if (!t.isThunk()) continue;
            Function real = t.getThunkedFunction(true);
            if (real != null) thunksOf.computeIfAbsent(real.getEntryPoint(), x -> new ArrayList<>()).add(t);
        }
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            Namespace ns = f.getParentNamespace();
            if (ns == null || ns.isGlobal() || ns.getSymbol().getSymbolType() != SymbolType.CLASS) continue;
            if (f.getName(true).startsWith("std::")) continue;
            if ("__thiscall".equals(f.getCallingConventionName())) continue;
            if (f.isThunk()) { thunks.add(f); continue; }
            if (f.getParameterCount() > 0 && f.getParameter(0) != null) {
                String t = f.getParameter(0).getDataType().getName();
                if (t.equals(ns.getName() + " *") || t.equals(ns.getName() + "*")) continue;
            }
            // k = number of integer/pointer register parameters. A parameter without a single-register storage (stack,
            // joined or unassigned) makes k unreliable: a declared param in x(k) would read as a hidden argument.
            int k = 0;
            boolean unknownStorage = false;
            for (Parameter p : f.getParameters()) {
                Register r = p.getRegister();
                if (r == null) { unknownStorage = true; break; }
                String rn = r.getName();
                if (rn.startsWith("x") || rn.startsWith("w")) {
                    if (!rn.substring(1).equals(Integer.toString(k))) { unknownStorage = true; break; }
                    k++;
                }
            }
            if (unknownStorage || k > 7) continue;
            // A variadic function spills x(k)..x7 into its va_list save area in the prologue, so it reads x(k) (and
            // x7) before writing them, and its callers load the first variadic argument into x(k). Not a hidden this.
            if (k < 6 && readsBeforeWrite(f, "x7")) continue;
            boolean body = readsBeforeWrite(f, "x" + k);
            int[] sites = new int[1];
            double ev = callSiteEvidence(f.getEntryPoint(), "x" + k, sites);
            for (Function tf : thunksOf.getOrDefault(f.getEntryPoint(), Collections.emptyList())) {
                int[] s2 = new int[1];
                double e2 = callSiteEvidence(tf.getEntryPoint(), "x" + k, s2);
                if (s2[0] > 0) { ev = (ev * sites[0] + e2 * s2[0]) / (sites[0] + s2[0]); sites[0] += s2[0]; }
            }
            String m = f.getName();
            boolean factory = m.startsWith("create") || m.equals("getInstance") || m.startsWith("shared") || m.startsWith("getShared");
            boolean callers = sites[0] >= 2 && ev >= 0.75;
            boolean h = callers || (body && !factory && !f.hasVarArgs());
            decided.put(f.getName(true) + "/" + f.getParameterCount(), h);
            if (!h) continue;
            hidden++;
            out.println(f.getEntryPoint() + "\t" + f.getName(true) + "\t" + f.getParameterCount() + "\tx" + k + "\tfalse\t" + (body ? "body" : "callers") + "\t" + sites[0] + "\t" + String.format("%.2f", ev));
            if (apply) { try { f.setCallingConvention("__thiscall"); applied++; } catch (Exception e) { println("fail " + f.getName(true) + ": " + e); } }
        }
        int thunkFixed = 0;
        for (Function t : thunks) {
            Function real = t.getThunkedFunction(true);
            Boolean h = real == null ? null : decided.get(real.getName(true) + "/" + real.getParameterCount());
            if (h == null || !h) continue;
            out.println(t.getEntryPoint() + "\t" + t.getName(true) + "\t" + t.getParameterCount() + "\t-\ttrue");
            if (apply) { try { t.setCallingConvention("__thiscall"); thunkFixed++; } catch (Exception e) { println("fail thunk " + t.getName(true) + ": " + e); } }
        }
        out.close();
        println("hidden-this members: " + hidden + (apply ? (", applied: " + applied + ", thunks: " + thunkFixed) : ""));
    }
}
