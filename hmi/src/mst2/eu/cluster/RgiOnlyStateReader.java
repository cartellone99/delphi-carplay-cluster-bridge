package mst2.eu.cluster;
import java.io.*;

/** Guidance only: no video slot, second-display negotiation or map ownership. */
final class RgiOnlyStateReader implements Runnable {
    private static final long STALE_MS=5500;
    private final RgiSettings settings;
    private final String statePath;
    private volatile boolean running=true;
    private String previous="";
    private long accepted,published;
    private boolean active;
    RgiOnlyStateReader(){this(new RgiSettings(),"/dev/shmem/mst2-eu-rgi.state");}
    RgiOnlyStateReader(RgiSettings settings,String statePath){
        this.settings=settings;this.statePath=statePath;
        // A file left by an earlier process is not proof of a new phone update.
        try{previous=read();}catch(IOException ignored){}
    }
    public void stop(){running=false;}
    private String read()throws IOException{
        File file=new File(statePath);long length=file.length();
        if(length<=0||length>8192)throw new IOException("bad guidance state length");
        byte[] bytes=new byte[(int)length];DataInputStream in=new DataInputStream(new FileInputStream(file));
        try{in.readFully(bytes);}finally{in.close();}return new String(bytes,"UTF-8");
    }
    void tick(long now){
        if(!settings.isEnabled()||Guard.killed()){
            if(active)Publisher.clear();active=false;
            // Remember disabled states without displaying them. Enabling waits
            // for a changed producer revision rather than resurrecting this file.
            try{previous=read();}catch(IOException ignored){}
            return;
        }
        try{
            String text=read();
            if(!text.equals(previous)){
                Snapshot state=Snapshot.parse(text);previous=text;accepted=now;active=state.active;
                Publisher.send(state);published=now;
            }else if(active&&now-accepted>STALE_MS){active=false;Publisher.clear();published=now;}
            else if(active&&now-published>=1000){Publisher.send(Snapshot.parse(text));published=now;}
        }catch(Exception error){
            Stage.inc(Stage.STATE_READ_FAILED);
            if(active&&now-accepted>STALE_MS){active=false;Publisher.clear();published=now;}
        }
    }
    public void run(){
        int ticks=0;
        while(running){
            tick(System.currentTimeMillis());
            if(ticks<480&&++ticks==480){try{Guard.confirm();}catch(Exception ignored){}}
            try{Thread.sleep(250);}catch(InterruptedException ignored){}
        }
        if(active)Publisher.clear();
    }
}
