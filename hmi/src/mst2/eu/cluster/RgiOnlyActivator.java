package mst2.eu.cluster;
import org.osgi.framework.BundleActivator;
import org.osgi.framework.BundleContext;
public final class RgiOnlyActivator implements BundleActivator {
    private RgiOnlyStateReader reader;
    public void start(BundleContext context){
        reader=new RgiOnlyStateReader();Thread thread=new Thread(reader,"mst2-rgi-only-hmi");
        thread.setDaemon(true);thread.start();
    }
    public void stop(BundleContext context){if(reader!=null){reader.stop();reader=null;}Publisher.clear();}
}
