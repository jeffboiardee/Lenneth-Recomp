// Prints the entry points of the given functions (from a TSV with the entry in column 1) and of every function that
// calls them directly or through a thunk. Used to find bodies whose decompile changed after a prototype fix.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Reference;
import java.io.*;
import java.util.*;
public class GhidraCallersOf extends GhidraScript {
    public void run() throws Exception {
        String[] a = getScriptArgs();
        Set<Address> targets = new HashSet<>();
        BufferedReader r = new BufferedReader(new FileReader(a[0]));
        String line = r.readLine();
        while ((line = r.readLine()) != null) targets.add(toAddr(line.split("\t")[0]));
        r.close();
        Set<Address> all = new HashSet<>(targets);
        for (Function t : currentProgram.getFunctionManager().getFunctions(true)) {
            if (!t.isThunk()) continue;
            Function real = t.getThunkedFunction(true);
            if (real != null && targets.contains(real.getEntryPoint())) all.add(t.getEntryPoint());
        }
        Set<Address> out = new TreeSet<>(targets);
        for (Address t : all)
            for (Reference ref : getReferencesTo(t)) {
                if (!ref.getReferenceType().isCall()) continue;
                Function c = getFunctionContaining(ref.getFromAddress());
                if (c != null) out.add(c.getEntryPoint());
            }
        PrintWriter w = new PrintWriter(a[1]);
        for (Address x : out) w.println("0x" + x.toString());
        w.close();
        println("affected functions: " + out.size());
    }
}
