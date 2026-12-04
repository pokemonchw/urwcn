//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
public class history_buffer_producers_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   Set<String> seen=new LinkedHashSet<>();
   for(long va:new long[]{0x4d4ef0,0x4d7cb0,0x45ad40,0x521cf0,0x587ab0,0x587300}) {
    var f=getFunctionContaining(toAddr(va)); if(!seen.add(f.getEntryPoint().toString())) continue;
    var result=dc.decompileFunction(f,60,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+(result.decompileCompleted()?result.getDecompiledFunction().getC():result.getErrorMessage())); out.flush();
   }
  } finally {dc.dispose();}
 }
}
