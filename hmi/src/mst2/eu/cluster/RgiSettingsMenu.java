package mst2.eu.cluster;
import java.io.IOException;

/** Controller for a future MIB/App-Connect toggle. Registering a visible menu
 * item requires the target HMI view/event binding; this class does not invent it. */
public final class RgiSettingsMenu {
    private static final RgiSettings SETTINGS=new RgiSettings();
    private RgiSettingsMenu(){}
    public static String getLabel(){return "Indicazioni CarPlay nel quadro";}
    public static boolean isEnabled(){return SETTINGS.isEnabled();}
    public static void setEnabled(boolean enabled)throws IOException{SETTINGS.setEnabled(enabled);}
}
