// The instrumented emulator is fixed to 480 x 960 at 200 dpi by phone.sh.
// Check the UI state. Changes in the water alone do not prove a tap worked.
import java.awt.image.BufferedImage;
import java.io.File;
import javax.imageio.ImageIO;

class TourFrame {
    private static int selected(BufferedImage shot,int x0,int y0,int x1,int y1) {
        int count=0;
        for(int x=x0;x<x1;x++)for(int y=y0;y<y1;y++) {
            int p=shot.getRGB(x,y);
            int dr=((p>>>16)&255)-247,dg=((p>>>8)&255)-223,db=(p&255)-176;
            if(dr*dr+dg*dg+db*db<350)count++;
        }
        return count;
    }
    public static void main(String[] args) throws Exception {
        BufferedImage shot=ImageIO.read(new File(args[0]));
        if(shot.getWidth()!=480||shot.getHeight()!=960)throw new IllegalStateException("Unexpected screen size");
        int ship=selected(shot,24,836,157,952);
        int walk=selected(shot,183,836,272,952);
        int deck=selected(shot,37,240,80,360);
        int a=selected(shot,83,240,125,360);
        System.out.printf("%s selected pixels ship=%d walk=%d V=%d A=%d%n",args[1],ship,walk,deck,a);
        boolean ok=switch(args[1]){
            case "exterior" -> ship>2460 && walk<800;
            case "deck","stairs" -> walk>1920 && ship<800;
            case "atlas" -> deck>980 && a<680 && walk<800;
            case "map-a" -> a>980 && deck<680 && walk<800;
            default -> false;
        };
        if(!ok)System.exit(1);
    }
}
