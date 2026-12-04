//@category Static source extraction
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.symbol.Reference;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Path;

public class bark_tool_Decompile extends GhidraScript {
    public void run() throws Exception {
        var decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);
        try (var out = new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0])));
             var literals = new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0] + ".literals.tsv")))) {
            literals.println("function\tinstruction\taddress\tsource");
            for (int index = 1; index < getScriptArgs().length; ++index) {
                var function = getFunctionContaining(toAddr(getScriptArgs()[index]));
                var entry = function.getEntryPoint();
                out.println("\n/* " + entry + " incoming references */");
                for (Reference reference : getReferencesTo(entry))
                    out.println("/* " + reference.getFromAddress() + ": " + reference.getReferenceType() + " */");
                var result = decompiler.decompileFunction(function, 180, monitor);
                out.println(result.getDecompiledFunction().getC());
                out.println("/* Calls in " + entry + ":");
                var instructions = currentProgram.getListing().getInstructions(function.getBody(), true);
                while (instructions.hasNext()) {
                    var instruction = instructions.next();
                    if (instruction.getFlowType().isCall())
                        out.println(instruction.getAddress() + " " + instruction);
                    for (Reference reference : instruction.getReferencesFrom()) {
                        var address = reference.getToAddress();
                        if (!reference.getReferenceType().isData() || !currentProgram.getMemory().contains(address))
                            continue;
                        var text = new StringBuilder();
                        for (int byteIndex = 0; byteIndex < 1024; ++byteIndex) {
                            int value = getByte(address.add(byteIndex)) & 255;
                            if (value == 0) {
                                if (text.length() > 2)
                                    literals.println(entry + "\t" + instruction.getAddress() + "\t" + address + "\t" + text);
                                break;
                            }
                            if (value < 32 && value != 9 && value != 10 && value != 13)
                                break;
                            if (value == 9) text.append("\\t");
                            else if (value == 10) text.append("\\n");
                            else if (value == 13) text.append("\\r");
                            else text.append((char)value);
                        }
                    }
                }
                out.println("*/");
                out.flush();
                literals.flush();
            }
        } finally {
            decompiler.dispose();
        }
    }
}
