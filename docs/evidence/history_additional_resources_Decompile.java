//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
public class history_additional_resources_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   for(long va:new long[]{0x41cf67,0x41d079,0x41d19b,0x41dd95,0x42576e,0x4258fe,0x432884,0x43f276,0x44f029,0x532b58,0x43531c}) {
    var f=getFunctionContaining(toAddr(va)); var result=dc.decompileFunction(f,90,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+result.getDecompiledFunction().getC()); out.flush();
   }
  } finally {dc.dispose();}
 }
}
