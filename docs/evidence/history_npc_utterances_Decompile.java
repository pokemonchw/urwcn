//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
public class history_npc_utterances_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   for(long va:new long[]{0x540fc0,0x540ef0,0x561480,0x562bd0,0x429866,0x426f44,0x426fbd,0x425780,0x425910}) {
    var f=getFunctionContaining(toAddr(va)); var r=dc.decompileFunction(f,90,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+(r.decompileCompleted()?r.getDecompiledFunction().getC():r.getErrorMessage()));out.flush();
   }
  } finally {dc.dispose();}
 }
}
