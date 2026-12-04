//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
public class history_indirect_hearing_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   Set<String> seen=new LinkedHashSet<>();
   for(long va:new long[]{0x519f1a,0x530333,0x5239c0,0x51c630,0x51d1c0,0x4adca0}) {
    var f=getFunctionContaining(toAddr(va)); if(!seen.add(f.getEntryPoint().toString())) continue;
    var result=dc.decompileFunction(f,60,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+(result.decompileCompleted()?result.getDecompiledFunction().getC():result.getErrorMessage())); out.flush();
   }
  } finally {dc.dispose();}
 }
}
