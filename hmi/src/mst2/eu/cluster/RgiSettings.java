package mst2.eu.cluster;
import java.io.*;

/** Shared with the standalone sender. Missing/partial/invalid data means OFF. */
final class RgiSettings {
    static final String PATH="/persistence/mst2-eu-rgi-enabled";
    private final String path;
    RgiSettings(){this(PATH);}
    RgiSettings(String path){if(path==null)throw new IllegalArgumentException("path");this.path=path;}
    private int readValue(){
        try{FileInputStream in=new FileInputStream(path);try{
            int value=in.read(),newline=in.read(),extra=in.read();
            if(newline!=10||extra!=-1||(value!='0'&&value!='1'))return -1;
            return value-'0';
        }finally{in.close();}}catch(IOException error){return -1;}
    }
    synchronized boolean isEnabled(){return readValue()==1;}
    synchronized void setEnabled(boolean enabled)throws IOException{
        // A partial write is disabled by both readers; no permissive prefix match.
        FileOutputStream out=new FileOutputStream(path);
        try{out.write(enabled?'1':'0');out.write(10);out.getFD().sync();}finally{out.close();}
        if(readValue()!=(enabled?1:0))throw new IOException("RGI setting was not saved");
    }
}
