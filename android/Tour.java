package fi.haiko650.titanic1912;

import android.app.Activity;
import android.content.Intent;
import android.content.ActivityNotFoundException;
import android.graphics.Color;
import android.os.Bundle;
import android.view.View;
import android.view.WindowInsets;
import android.webkit.WebSettings;
import android.webkit.WebView;
import android.webkit.WebViewClient;
import android.webkit.WebResourceRequest;
import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.io.IOException;

public final class Tour extends Activity {
    private WebView tour;
    private static final String ORIGIN = "https://appassets.androidplatform.net/";
    private static final int FLAGS = View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
            | View.SYSTEM_UI_FLAG_FULLSCREEN | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY;

    @Override public void onCreate(Bundle b) {
        super.onCreate(b);
        tour = new WebView(this);
        tour.setBackgroundColor(Color.rgb(13,39,55));
        setContentView(tour);
        tour.setOnApplyWindowInsetsListener((v, w) -> {
            v.setPadding(w.getSystemWindowInsetLeft(), w.getSystemWindowInsetTop(),
                         w.getSystemWindowInsetRight(), w.getSystemWindowInsetBottom());
            return w;
        });
        WebSettings settings = tour.getSettings();
        settings.setAllowFileAccess(false);
        settings.setAllowContentAccess(false);
        settings.setBlockNetworkLoads(true);
        settings.setDomStorageEnabled(false);
        settings.setJavaScriptEnabled(true);
        settings.setSupportZoom(false);
        settings.setUseWideViewPort(true);
        settings.setTextZoom(100);
        tour.setWebViewClient(new WebViewClient() {
            @Override public boolean shouldOverrideUrlLoading(WebView w, WebResourceRequest r) {
                if(r.hasGesture() && r.isForMainFrame() && "https".equals(r.getUrl().getScheme())) {
                    try { startActivity(new Intent(Intent.ACTION_VIEW, r.getUrl())); }
                    catch(ActivityNotFoundException ignored) {}
                }
                return true;
            }
        });
        try (InputStream input = getAssets().open("index.html");
             ByteArrayOutputStream out = new ByteArrayOutputStream()) {
            byte[] chunk = new byte[8192];
            int count;
            while ((count = input.read(chunk)) != -1) out.write(chunk, 0, count);
            String html = out.toString("UTF-8")
              .replace("id=\"expand\"", "id=\"expand\" hidden")
              .replace("e.target='_blank'", "e.target='_self'");
            // Let the first native frame and window insets settle before starting WebGL.
            tour.postDelayed(() -> {
                if (!isFinishing() && !isDestroyed()) {
                    tour.loadDataWithBaseURL(ORIGIN, html, "text/html", "UTF-8", ORIGIN);
                }
            }, 550);
        } catch (IOException e) { throw new IllegalStateException(e); }
    }

    @Override public void onWindowFocusChanged(boolean focus) {
        super.onWindowFocusChanged(focus);
        if (focus) getWindow().getDecorView().setSystemUiVisibility(FLAGS);
    }
    @Override public void onBackPressed() {
        tour.evaluateJavascript("(()=>{let d=document.querySelector('dialog[open]');"
          + "if(d){d.close();return true}if(typeof walking!=='undefined'&&walking){mode(false);return true}return false})()",
          s -> { if (!"true".equals(s)) finish(); });
    }
    @Override public void onPause() { tour.onPause();super.onPause(); }
    @Override public void onResume() { super.onResume();tour.onResume(); }
    @Override public void onDestroy() { tour.destroy();super.onDestroy(); }
}
