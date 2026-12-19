// Decompiles every function listed in a reachability TSV to C.
//
// Run through analyzeHeadless with the TSV as the script argument:
//   analyzeHeadless analysis/ghidra_project libMyGame -process libMyGame.so -noanalysis \
//     -scriptPath matching -postScript GhidraDecompileBoot.java analysis/boot_path_from_jni.tsv analysis/boot_decomp
//
// Writes one .c file per function into the output directory, plus an index.tsv
// that maps each entry address to its file.
//
// An optional third argument "create" makes a function at any entry address that has none yet,
// for jump-table and pointer-table targets that Ghidra did not discover on its own.

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

import java.io.File;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Paths;
import java.util.List;

public class GhidraDecompileBoot extends GhidraScript {
    private static final int TIMEOUT_SECONDS = 120;

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length != 2 && args.length != 3) {
            printerr("usage: GhidraDecompileBoot.java <reachable.tsv> <outdir> [create]");
            return;
        }
        boolean createMissing = args.length == 3 && args[2].equals("create");
        File outDir = new File(args[1]);
        outDir.mkdirs();

        List<String> lines = Files.readAllLines(Paths.get(args[0]));
        DecompInterface ifc = new DecompInterface();
        ifc.openProgram(currentProgram);

        int ok = 0;
        int failed = 0;
        try (PrintWriter index = new PrintWriter(new File(outDir, "index.tsv"))) {
            index.println("name\tentry\tfile\tstatus");
            for (int i = 1; i < lines.size(); i++) {
                String[] cols = lines.get(i).split("\t");
                if (cols.length < 2) {
                    continue;
                }
                String name = cols[0];
                String entryText = cols[1].trim();
                long entry = Long.parseUnsignedLong(entryText.replace("0x", ""), 16);
                Address addr = toAddr(entry);
                Function f = getFunctionAt(addr);
                if (f == null && createMissing) {
                    f = createFunction(addr, null);
                }
                if (f == null) {
                    index.println(name + "\t" + entryText + "\t\tno_function");
                    failed++;
                    continue;
                }
                DecompileResults res = ifc.decompileFunction(f, TIMEOUT_SECONDS, monitor);
                if (res == null || !res.decompileCompleted()) {
                    String reason = res == null ? "null" : res.getErrorMessage();
                    index.println(name + "\t" + entryText + "\t\tdecompile_failed:" + reason);
                    failed++;
                    continue;
                }
                String fileName = entryText + ".c";
                try (PrintWriter out = new PrintWriter(new File(outDir, fileName))) {
                    out.println("// " + f.getName() + " @ " + entryText);
                    out.println(res.getDecompiledFunction().getC());
                }
                index.println(name + "\t" + entryText + "\t" + fileName + "\tok");
                ok++;
            }
        }
        println("decompiled ok=" + ok + " failed=" + failed);
        ifc.dispose();
    }
}
