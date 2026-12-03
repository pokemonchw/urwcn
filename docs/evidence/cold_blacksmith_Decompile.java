//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
public class cold_blacksmith_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   for(long va:new long[]{0x5837b0,0x55fd00,0x55fe60,0x55f450,0x55ea60,0x4d4600,0x53c220,0x53c480,0x49c7d0,0x49c0b0,0x49c300,0x49b970,0x49bb30,0x49b040,0x55ec00,0x48e420,0x4fe2b0,0x55e4d0,0x4199b0,0x419610,0x523410,0x4d71b0,0x563840}) {
    var f=getFunctionContaining(toAddr(va)); var result=dc.decompileFunction(f,180,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+result.getDecompiledFunction().getC()); out.flush();
   }
  } finally {dc.dispose();}
 }
}
