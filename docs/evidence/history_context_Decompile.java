//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
public class history_context_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   for(long va:new long[]{0x405340,0x5627a0,0x4aaf20,0x4d4ef0,0x4e7ef0,0x501790,0x4d5150,0x562e30,0x562ed0,0x489dd0}) {
    var f=getFunctionContaining(toAddr(va)); var result=dc.decompileFunction(f,180,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+result.getDecompiledFunction().getC()); out.flush();
   }
  } finally {dc.dispose();}
 }
}
