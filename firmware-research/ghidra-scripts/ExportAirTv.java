import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.util.*;
public class ExportAirTv extends GhidraScript {
 public void run() throws Exception {
  File out=new File(getScriptArgs()[0]);out.mkdirs();
  DecompInterface dec=new DecompInterface();dec.openProgram(currentProgram);
  long[] strings={0x2d66e4L,0x2e70f4L,0x34a574L,0x34d6ccL,0x35c8ecL,0x35cdf4L,0x2ece38L};
  Set<Function> selected=new LinkedHashSet<>();
  try(PrintWriter index=new PrintWriter(new File(out,"references.tsv"))){
   for(long value:strings){
    Address address=toAddr(value);
    for(Reference ref:currentProgram.getReferenceManager().getReferencesTo(address)){
     Function fn=getFunctionContaining(ref.getFromAddress());index.println(address+"\t"+ref.getFromAddress()+"\t"+(fn==null?"none":fn.getEntryPoint()));if(fn!=null)selected.add(fn);
    }
   }
  }
  for(long address:new long[]{0x251d3cL,0x251f68L,0x251be8L,0x145574L,0x252d30L,0x252e98L,0x2531f4L,0x252abcL}){Function fn=getFunctionContaining(toAddr(address));if(fn!=null)selected.add(fn);}
  try(PrintWriter index=new PrintWriter(new File(out,"functions.tsv"))){
   FunctionIterator it=currentProgram.getFunctionManager().getFunctions(true);while(it.hasNext()){Function fn=it.next();index.println(fn.getEntryPoint()+"\t"+fn.getName());}
  }
  for(Function fn:selected){DecompileResults result=dec.decompileFunction(fn,90,monitor);if(result.decompileCompleted())try(PrintWriter writer=new PrintWriter(new File(out,Long.toHexString(fn.getEntryPoint().getOffset())+".c"))){writer.println(result.getDecompiledFunction().getC());}}
  dec.dispose();println("Exported "+selected.size()+" relevant functions to "+out);
 }
}
