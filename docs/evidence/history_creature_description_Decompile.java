//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
public class history_creature_description_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   for(long va:new long[]{0x4af0ab,0x4af2ad,0x4af481,0x4af68a,0x421005,0x422172}) {
    var f=getFunctionContaining(toAddr(va)); var r=dc.decompileFunction(f,90,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" at "+toAddr(va)+" */\n"+(r.decompileCompleted()?r.getDecompiledFunction().getC():r.getErrorMessage()));out.flush();
   }
  } finally {dc.dispose();}
 }
}
