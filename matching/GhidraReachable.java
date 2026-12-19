// Computes the functions reachable from libMyGame.so's JNI exports.
//
// Run through analyzeHeadless from the repository root:
//   analyzeHeadless analysis/ghidra_project libMyGame -import <so> -overwrite \
//     -scriptPath matching -postScript GhidraReachable.java analysis/reachable_from_jni.tsv
//
// Reachability follows code references out of each function (calls, jumps and
// address-forming references). Pass a second argument "vtables" to also follow
// pointer-sized words that point into .text from referenced data, which covers
// C++ vtables but expands the set to nearly the whole binary. Indirect calls with
// no static target are counted but not followed. A third argument, a comma-separated
// list of exact root names (e.g. Java_org_cocos2dx_lib_Cocos2dxRenderer_nativeInit),
// restricts the traversal to those JNI exports.

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSpace;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionManager;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.listing.Listing;
import ghidra.program.model.listing.Program;
import ghidra.program.model.mem.Memory;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.symbol.FlowType;
import ghidra.program.model.symbol.Reference;
import ghidra.program.model.symbol.Symbol;
import ghidra.program.model.symbol.SymbolTable;

import java.io.PrintWriter;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import java.util.Deque;
import java.util.HashMap;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.HashSet;
import java.util.TreeMap;

public class GhidraReachable extends GhidraScript {
    private static final int MAX_VTABLE_SLOTS = 256;

    private boolean followVtables;

    private Program program;
    private FunctionManager fm;
    private Listing listing;
    private Memory mem;
    private AddressSpace space;
    private SymbolTable symtab;
    private long textStart;
    private long textEnd;

    private final Map<Long, Function> reached = new LinkedHashMap<>();
    private final Map<Long, String> via = new HashMap<>();
    private final Deque<Long> queue = new ArrayDeque<>();
    private final Map<Long, Set<Long>> callers = new HashMap<>();
    private final Map<Long, Integer> indirectCalls = new HashMap<>();
    private final Map<String, Set<Long>> externals = new TreeMap<>();

    @Override
    protected void run() throws Exception {
        String[] args = getScriptArgs();
        String outPath = args.length > 0 ? args[0] : "analysis/reachable_from_jni.tsv";
        followVtables = args.length > 1 && args[1].equals("vtables");
        Set<String> rootFilter = args.length > 2 && !args[2].isEmpty()
                ? new HashSet<>(Arrays.asList(args[2].split(",")))
                : null;

        program = currentProgram;
        fm = program.getFunctionManager();
        listing = program.getListing();
        mem = program.getMemory();
        space = program.getAddressFactory().getDefaultAddressSpace();
        symtab = program.getSymbolTable();

        MemoryBlock text = mem.getBlock(".text");
        textStart = text.getStart().getOffset();
        textEnd = text.getEnd().getOffset();

        List<Function> roots = new ArrayList<>();
        for (Function f : fm.getFunctions(true)) {
            boolean selected = rootFilter != null
                    ? rootFilter.contains(f.getName())
                    : f.getName().startsWith("Java_");
            if (selected) {
                roots.add(f);
            }
        }
        if (args.length > 3 && !args[3].isEmpty()) {
            for (String line : java.nio.file.Files.readAllLines(java.nio.file.Paths.get(args[3]))) {
                String hex = line.trim();
                if (hex.isEmpty()) {
                    continue;
                }
                Address addr = space.getAddress(Long.parseLong(hex, 16));
                Function f = fm.getFunctionAt(addr);
                if (f == null) {
                    if (listing.getInstructionAt(addr) == null) {
                        disassemble(addr);
                    }
                    f = createFunction(addr, null);
                }
                if (f != null && !roots.contains(f)) {
                    roots.add(f);
                }
            }
        }
        roots.sort(Comparator.comparingLong(f -> f.getEntryPoint().getOffset()));
        for (Function r : roots) {
            visit(r, "jni_export");
        }

        while (!queue.isEmpty()) {
            long key = queue.poll();
            scanFunction(key, reached.get(key));
        }

        writeFunctions(outPath, roots.size());
        writeExternals(outPath.replace(".tsv", "_externals.tsv"));
        println(String.format("roots=%d reachable=%d externals=%d -> %s",
                roots.size(), reached.size(), externals.size(), outPath));
    }

    private void visit(Function f, String how) {
        long key = f.getEntryPoint().getOffset();
        if (!reached.containsKey(key)) {
            reached.put(key, f);
            via.put(key, how);
            queue.add(key);
        }
    }

    private void addEdge(long src, Function target, String how) {
        long tkey = target.getEntryPoint().getOffset();
        callers.computeIfAbsent(tkey, k -> new HashSet<>()).add(src);
        visit(target, how);
    }

    private void addExternal(String name, long src) {
        externals.computeIfAbsent(name, k -> new HashSet<>()).add(src);
    }

    private void scanFunction(long key, Function func) throws Exception {
        InstructionIterator it = listing.getInstructions(func.getBody(), true);
        while (it.hasNext()) {
            Instruction inst = it.next();
            FlowType flow = inst.getFlowType();
            if (flow.isCall() && flow.isComputed()) {
                indirectCalls.merge(key, 1, Integer::sum);
            }
            for (Reference ref : inst.getReferencesFrom()) {
                Address to = ref.getToAddress();
                if (to == null || !to.isMemoryAddress()) {
                    continue;
                }
                Function target = fm.getFunctionAt(to);
                if (target != null) {
                    if (target.isExternal()) {
                        addExternal(target.getName(), key);
                    } else {
                        addEdge(key, target, "call_from_" + Long.toHexString(key));
                    }
                    continue;
                }
                MemoryBlock blk = mem.getBlock(to);
                if (blk == null || blk.isExecute()) {
                    continue;
                }
                if (blk.getName().startsWith("EXTERNAL")) {
                    Symbol s = symtab.getPrimarySymbol(to);
                    addExternal(s != null ? s.getName() : "?", key);
                    continue;
                }
                if (followVtables) {
                    followPointers(key, to);
                }
            }
        }
    }

    private void followPointers(long src, Address start) {
        for (int i = 0; i < MAX_VTABLE_SLOTS; i++) {
            long value;
            try {
                value = mem.getLong(start.add(8L * i));
            } catch (Exception e) {
                break;
            }
            if (value < textStart || value > textEnd) {
                break;
            }
            Function t = fm.getFunctionAt(space.getAddress(value));
            if (t != null) {
                addEdge(src, t, "data_ptr_from_" + Long.toHexString(src));
            }
        }
    }

    private void writeFunctions(String path, int rootCount) throws Exception {
        long totalBytes = 0;
        try (PrintWriter out = new PrintWriter(path)) {
            out.println("name\tentry\tsize\tvia\tcallers\tindirect_calls");
            for (Map.Entry<Long, Function> e : reached.entrySet()) {
                long key = e.getKey();
                Function f = e.getValue();
                long size = f.getBody().getNumAddresses();
                totalBytes += size;
                int callerCount = callers.containsKey(key) ? callers.get(key).size() : 0;
                out.println(String.format("%s\t0x%x\t%d\t%s\t%d\t%d", f.getName(), key, size,
                        via.get(key), callerCount, indirectCalls.getOrDefault(key, 0)));
            }
        }
        println(String.format("roots=%d functions=%d bytes=%d", rootCount, reached.size(), totalBytes));
    }

    private void writeExternals(String path) throws Exception {
        try (PrintWriter out = new PrintWriter(path)) {
            out.println("symbol\tcaller_count");
            for (Map.Entry<String, Set<Long>> e : externals.entrySet()) {
                out.println(e.getKey() + "\t" + e.getValue().size());
            }
        }
    }
}
