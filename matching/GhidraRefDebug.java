import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.*;
public class GhidraRefDebug extends GhidraScript {
    public void run() throws Exception {
        for (String a : getScriptArgs()) {
            Function f = getFunctionAt(toAddr(a));
            int calls = 0, other = 0;
            for (Reference r : getReferencesTo(toAddr(a))) { if (r.getReferenceType().isCall()) calls++; else other++; }
            println(a + " " + (f == null ? "nofunc" : f.getName(true) + " thunk=" + f.isThunk() + " ns=" + f.getParentNamespace().getName(true) + " cc=" + f.getCallingConventionName() + " params=" + f.getParameterCount()) + " callrefs=" + calls + " otherrefs=" + other);
            if (f != null) for (Symbol s : currentProgram.getSymbolTable().getSymbols(f.getName(), f.getParentNamespace())) println("   sym " + s.getAddress() + " " + s.getSymbolType());
        }
    }
}
