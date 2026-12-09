package mst2.eu.cluster;
import java.io.*;
class Publisher {static int sends,clears;static Snapshot last;static void send(Snapshot s){sends++;last=s;}static void clear(){clears++;last=null;}static void reset(){sends=clears=0;last=null;}}
class Guard {static boolean kill;static boolean killed(){return kill;}static boolean confirm(){return true;}}
class Stage {static final int STATE_READ_FAILED=1;static void inc(int n){}}
public class RgiOnlyCheck {
 static int checks,failures;static void check(boolean x,String name){checks++;if(!x){failures++;System.out.println("FAIL: "+name);}}
 static void write(String path,String text)throws Exception{FileOutputStream o=new FileOutputStream(path);try{o.write(text.getBytes("UTF-8"));}finally{o.close();}}
 static String state(int n){return "active=1\ntype=2\nangle=90\ndist=500\nstreet=Via Roma\nrevision="+n+"\n";}
 public static void main(String[] args)throws Exception{String dir=args[0],file=dir+"/enabled",snapshot=dir+"/state";new File(file).delete();RgiSettings s=new RgiSettings(file);check(!s.isEnabled(),"missing means OFF");
 String[] invalid={"1","1\nextra","true\n","1\r\n","","2\n"};for(int i=0;i<invalid.length;i++){write(file,invalid[i]);check(!s.isEnabled(),"invalid/partial setting disabled");}
 s.setEnabled(true);check(s.isEnabled()&&new RgiSettings(file).isEnabled(),"choice saved and read after restart");s.setEnabled(false);check(!new RgiSettings(file).isEnabled(),"OFF persisted");
 Publisher.reset();write(snapshot,state(0));RgiOnlyStateReader r=new RgiOnlyStateReader(s,snapshot);r.tick(0);check(Publisher.sends==0,"disabled never publishes");s.setEnabled(true);r.tick(250);check(Publisher.sends==0,"enable does not resurrect frozen snapshot");write(snapshot,state(1));r.tick(500);check(Publisher.sends==1&&Publisher.last.active,"new RGI update publishes");
 s.setEnabled(false);r.tick(750);check(Publisher.clears==1,"OFF clears guidance");r.tick(1000);check(Publisher.clears==1,"OFF clears once");s.setEnabled(true);r.tick(1250);check(Publisher.sends==1,"reenable waits for new data");write(snapshot,state(2));r.tick(1500);check(Publisher.sends==2,"new subscription can publish");r.tick(7001);int before=Publisher.sends;check(Publisher.clears==2,"stale clears");r.tick(7250);check(Publisher.sends==before,"stale cannot reappear");
 write(snapshot,state(3));r.tick(7500);Guard.kill=true;r.tick(7750);check(Publisher.clears==3,"kill clears");Guard.kill=false;r.tick(8000);check(Publisher.sends==before+1,"kill recovery waits for changed state");write(snapshot,state(4));r.tick(8250);check(Publisher.last!=null&&Publisher.last.distance==500,"fresh recovery");
 try{new RgiSettings(dir+"/missing-directory/setting").setEnabled(true);check(false,"write failure reported");}catch(IOException expected){check(true,"write failure reported");}
 write(snapshot,state(5));RgiOnlyStateReader restarted=new RgiOnlyStateReader(s,snapshot);int count=Publisher.sends;restarted.tick(8500);check(Publisher.sends==count,"process restart ignores preexisting active file");write(snapshot,state(6));restarted.tick(8750);check(Publisher.sends==count+1,"process restart accepts next producer revision");
 System.out.println("RGI-only setting/reader: "+checks+" checks, "+failures+" failures");if(failures!=0)System.exit(1);
 }
}

