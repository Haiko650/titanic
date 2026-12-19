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
        int deck=selected(shot,37,145,80,385);
        int a=selected(shot,83,145,125,385);
        if (args[1].equals("atlas") || args[1].equals("map-a")) {
            int x=args[1].equals("atlas")?57:104;
            // Look for a single rounded rectangle. Gold text and map pins
            // also use this colour but do not span a full tab height.
            int first=0,last=0,start=145;
            for(int y=145;y<385;y++) {
                if(selected(shot,x-18,y,x+18,y+1)<13)start=y+1;
                else if(y-start>last-first){first=start;last=y;}
            }
            if(last-first<28 || last-first>54)throw new IllegalStateException("Missing highlighted deck tab, longest band "+(last-first+1));
            System.out.printf("Active tab spans rows %d to %d%n",first,last);
            java.nio.file.Files.writeString(java.nio.file.Path.of("/tmp/tour-tab-y"),Integer.toString((first+last)/2));
        }
        if (args[1].equals("exterior") || args[1].equals("stairs")) {
            int lit=0;
            for(int x=140;x<340;x++)if((shot.getRGB(x,30)&0xffffff)!=0)lit++;
            if(lit<160)throw new IllegalStateException("Top of display is letterboxed");
        }
        System.out.printf("%s selected pixels ship=%d walk=%d V=%d A=%d%n",args[1],ship,walk,deck,a);
        boolean ok=switch(args[1]){
            case "exterior","bridge-outside" -> ship>2460 && walk<800;
            case "deck","bridge","stairs","wireless" -> walk>1920 && ship<800;
            case "atlas" -> deck>980 && a<680 && walk<800;
            case "map-a" -> a>980 && deck<680 && walk<800;
            default -> false;
        };
        if(!ok)System.exit(1);
    }
}
