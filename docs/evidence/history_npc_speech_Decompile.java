//@category Static source extraction
import ghidra.app.decompiler.*;
import ghidra.app.script.GhidraScript;
import java.io.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
public class history_npc_speech_Decompile extends GhidraScript {
 public void run() throws Exception {
  DecompInterface dc=new DecompInterface(); dc.toggleCCode(true); dc.openProgram(currentProgram);
  try(PrintWriter out=new PrintWriter(Files.newBufferedWriter(Path.of(getScriptArgs()[0]),StandardCharsets.UTF_8))) {
   Set<String> seen=new LinkedHashSet<>();
   for(long va:new long[]{0x4227a0,0x425cef,0x426338,0x42650b,0x426fe9,0x42986a,0x4299f7,0x429b07,0x453f7c,0x454060,0x51ab60,0x51abee,0x51c7b6,0x51c86f,0x51d38a,0x5319f7,0x531e05,0x533786,0x5337e2,0x543e09,0x544172,0x544271,0x544321,0x5449a1,0x545039,0x5450fb,0x5460c0,0x54614c,0x546181,0x546d86,0x4e9c00}) {
    var f=getFunctionContaining(toAddr(va)); if(!seen.add(f.getEntryPoint().toString())) continue;
    var result=dc.decompileFunction(f,60,monitor);
    out.println("\n/* Function "+f.getEntryPoint()+" */\n"+(result.decompileCompleted()?result.getDecompiledFunction().getC():result.getErrorMessage())); out.flush();
   }
  } finally {dc.dispose();}
 }
}
