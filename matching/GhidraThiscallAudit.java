// Lists (and with "apply" as the second argument, fixes) C++ member functions whose calling convention is not
// __thiscall, so call sites decompile without the implicit `this`. Static members are recognised by the mangled
// name having no 'this' qualifier info; we treat a function as a member when its parent namespace is a class
// (Ghidra GhidraClass) or the demangled form is Class::method and the method is not known static.
//   analyzeHeadless analysis/ghidra_project libMyGame -process libMyGame.so -noanalysis -scriptPath matching \
//     -postScript GhidraThiscallAudit.java <out.tsv> [apply]
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;
import ghidra.program.model.symbol.Namespace;
import ghidra.program.model.symbol.SymbolType;
import java.io.PrintWriter;

public class GhidraThiscallAudit extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        boolean apply = args.length > 1 && args[1].equals("apply");
        PrintWriter out = new PrintWriter(args[0]);
        out.println("entry\tname\tconvention\tthunk\tparams");
        int n = 0, fixed = 0;
        FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
        while (it.hasNext()) {
            Function f = it.next();
            Namespace ns = f.getParentNamespace();
            if (ns == null || ns.isGlobal()) continue;
            if (ns.getSymbol().getSymbolType() != SymbolType.CLASS) continue;
            String full = f.getName(true);
            if (full.startsWith("std::")) continue;
            String cc = f.getCallingConventionName();
            if ("__thiscall".equals(cc)) continue;
            // The mangled symbol of a static member has no CV/ref qualifier and Ghidra marks it via the demangler
            // as "static" in the comment; skip functions explicitly flagged static by the demangler.
            if (f.getComment() != null && f.getComment().contains("static")) continue;
            // An explicit first parameter that points to the class already carries `this`.
            if (f.getParameterCount() > 0 && f.getParameter(0) != null) {
                String t = f.getParameter(0).getDataType().getName();
                if (t.equals(ns.getName() + " *") || t.equals(ns.getName() + "*")) continue;
            }
            n++;
            out.println(f.getEntryPoint() + "\t" + full + "\t" + cc + "\t" + f.isThunk() + "\t" + f.getParameterCount());
            if (apply) {
                try { f.setCallingConvention("__thiscall"); fixed++; } catch (Exception e) { }
            }
        }
        out.close();
        println("non-thiscall class members: " + n + (apply ? (", set to __thiscall: " + fixed) : ""));
    }
}
