//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
public class history_diagnostics_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   for(long va:new long[]{0x432ec0,0x433e10,0x421690,0x436390}) {
    var f=getFunctionContaining(toAddr(va)); var result=dc.decompileFunction(f,180,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+result.getDecompiledFunction().getC()); out.flush();
   }
  } finally {dc.dispose();}
 }
}
