//@category Static source extraction
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import java.io.PrintWriter;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.HashMap;
import java.util.Map;

public class blacksmith_CallGraph extends GhidraScript {
    public void run() throws Exception {
        Function root = getFunctionAt(toAddr(getScriptArgs()[1]));
        Map<Function, Function> parent = new HashMap<>();
        ArrayDeque<Function> queue = new ArrayDeque<>();
        parent.put(root, null);
        queue.add(root);
        while (!queue.isEmpty()) {
            Function function = queue.remove();
            for (Function called : function.getCalledFunctions(monitor)) {
                if (!parent.containsKey(called)) {
                    parent.put(called, function);
                    queue.add(called);
                }
            }
        }
        try (PrintWriter out = new PrintWriter(Files.newBufferedWriter(
                Path.of(getScriptArgs()[0]), StandardCharsets.UTF_8))) {
            out.println("root\t" + root.getEntryPoint());
            out.println("reachable_functions\t" + parent.size());
            for (int i = 2; i < getScriptArgs().length; ++i) {
                Function target = getFunctionAt(toAddr(getScriptArgs()[i]));
                out.println("target\t" + target.getEntryPoint() + "\treachable\t" + parent.containsKey(target));
                if (parent.containsKey(target)) {
                    ArrayList<String> path = new ArrayList<>();
                    for (Function node = target; node != null; node = parent.get(node))
                        path.add(node.getEntryPoint().toString());
                    Collections.reverse(path);
                    out.println(String.join(" -> ", path));
                }
            }
            ArrayList<Function> functions = new ArrayList<>(parent.keySet());
            functions.sort(Comparator.comparing(Function::getEntryPoint));
            for (Function function : functions)
                out.println("node\t" + function.getEntryPoint() + "\t" + function.getName() +
                    "\tparent\t" + (parent.get(function) == null ? "" : parent.get(function).getEntryPoint()));
        }
    }
}
