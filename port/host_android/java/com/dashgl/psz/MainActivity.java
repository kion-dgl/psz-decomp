package com.dashgl.psz;

import android.app.Activity;
import android.app.Presentation;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Rect;
import android.graphics.RectF;
import android.graphics.Typeface;
import android.hardware.display.DisplayManager;
import android.media.AudioAttributes;
import android.media.AudioFormat;
import android.media.AudioTrack;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Process;
import android.view.Display;
import android.view.Gravity;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.view.WindowManager;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;
import java.util.Locale;

public class MainActivity extends Activity {
    private static final int REQ_PICK_ROM = 1001;
    private static final int REQ_EXPORT_SAVE = 1002;
    private static final int REQ_IMPORT_SAVE = 1003;
    private static final int DS_W = 256;
    private static final int DS_WIDE_5_3_W = 320;
    private static final int DS_WIDE_16_10_W = 308;
    private static final int DS_WIDE_W = 342;
    private static final int DS_WIDE_21_9_W = 448;
    private static final int DS_H = 192;
    private static final float VW = 960f;
    private static final float VH = 544f;
    private static final String[] ASPECT_LABELS = {"Fit to Device", "4:3 (DS)", "5:3 (RG DS)", "16:10", "16:9", "21:9"};

    private static final String[] CLASS_NAMES = {
            "HUmar", "HUmarl", "RAmar", "RAmarl", "FOmar", "FOmarl",
            "HUnewm", "HUnewearl", "FOnewm", "FOnewearl",
            "HUcast", "HUcaseal", "RAcast", "RAcaseal"
    };
    private static final String[] CLASS_RACE = {
            "Human", "Human", "Human", "Human", "Human", "Human",
            "Newman", "Newman", "Newman", "Newman",
            "CAST", "CAST", "CAST", "CAST"
    };
    private static final String[] CLASS_ARCH = {
            "Male Hunter", "Female Hunter", "Male Ranger", "Female Ranger", "Male Force", "Female Force",
            "Male Hunter", "Female Hunter", "Male Force", "Female Force",
            "Male Hunter", "Female Hunter", "Male Ranger", "Female Ranger"
    };
    private static final String[] RACE_NAMES = {"Human", "CAST", "Newman"};
    private static final String[] RACE_DESC = {
            "The original race, and the most numerous. Well-balanced and suited for beginners.",
            "Artificial life forms. Can use traps. Suited for intermediate players.",
            "A lunar race skilled with techniques, but with low defense and HP. For advanced players."
    };
    private static final String[] CLASS_DESC = {
            "Well-balanced, and most skilled with striking weapons. Can use techniques as well.",
            "Less powerful than the HUmar, but more accurate. Well-rounded, and can use techniques as well.",
            "Excels at accurate ranged attacks. Can also use some techniques.",
            "Skilled with ranged weapons, and has high accuracy. Can also use some techniques.",
            "Can use all techniques, to great effect. More advanced FOmars can also use melee attacks.",
            "Unsuited for melee combat, but has unrivaled power with techniques.",
            "Can fight at any range, with powerful techniques and high evasion. But HP and attack power are low.",
            "Has higher evasion than any other class, and can balance melee combat and techniques.",
            "Has low defense, but can use all techniques with extreme effectiveness.",
            "Unsuited to melee combat due to low defense, but is unrivaled in power with techniques.",
            "A melee specialist with the highest HP and attack power. Cannot use techniques.",
            "Well-suited for melee combat, with top-level attack power and defense. Cannot use techniques.",
            "Accurate from afar, and balanced for offense and defense. Cannot use techniques.",
            "A ranged fighter with higher accuracy than any other class. Cannot use techniques."
    };
    private static final int[][] RACE_CLASSES = {
            {0, 1, 2, 3, 4, 5},
            {10, 11, 12, 13},
            {6, 7, 8, 9}
    };
    private static final String[][] SM_META = {
            {"Equip",           "Equip weapons, armor, units, and mags."},
            {"Items",           "Use consumables and manage carried items."},
            {"Palette",         "Customize the 6-slot Action Palette."},
            {"Mags",            "Feed and inspect your partner Mag."},
            {"Techs",           "View learned Photon Techniques."},
            {"Quest",           "View current quest objectives or abandon."},
            {"Quest Info",      "Check active quest details and target."},
            {"Abandon Quest",   "Cancel current quest and return to city."},
            {"Event",           "View personal story event options."},
            {"Party",           "Manage party and wireless connections."},
            {"System",          "Save, Options, or return to Title."},
            {"Save",            "Save your current character progress."},
            {"Return to Title", "Save and return to the Title Screen."},
            {"Options",         "Camera Auto-Follow, controls, and display settings."}
    };

    static {
        System.loadLibrary("psz");
    }

    private native int nativeInit(String romPath, String savePath);
    private native void nativeSetScale(int scale);
    private native void nativeSetBaseWidth(int baseW);
    private native void nativeSetWidescreen(int ws);
    private native void nativeSetSingleMode(int singleMode, int singleSwapped);
    private native void nativeSetFpsMode(int fps);
    private native int nativeSetRenderer(int backendId);
    private native int nativeGetActiveRenderer();
    private native int nativeGetSwapLcd();
    private native void nativeSetAnalog(int lx, int ly, int rx);
    private native void nativeSetExtraBtns(int mask);
    private native void nativeSetCameraOpts(int autoFollow, int rstickSens);
    private native void nativeSetControlOpts(int confirmSouth, int liveMenuWalk);
    private native void nativeSetSavePage(int page);
    private native int nativeConsumeOptionsRequest();
    private native int nativeStepFrame(int keyLo, int keyXy, int touchX, int touchY, int touchDown,
                                       Bitmap eng0Bmp, Bitmap eng1Bmp);
    private native int nativeCopyMidpoint(Bitmap eng0Bmp, Bitmap eng1Bmp);
    private native void nativeCopyEng1Alpha(Bitmap eng1AlphaBmp);
    private native int nativeGetFrontendUi(int[] outInts, byte[] outNames);
    private native int nativeGetFieldMap(int[] outHdr, byte[] outRooms);
    private native int nativeGetShopUi(byte[] outBytes);
    private native int nativeGetSubmenuUi(byte[] outBytes);
    private native int nativeGetAllSlots(int[] outInts, byte[] outNames);
    private native int[] nativeGetMenuIconsArgb();
    private native int[] nativeGetActIconsArgb(int bank);
    private native int[] nativeGetRaceArtArgb(int race);
    private native int nativeCopyClassArtArgb(int[] dstArgb);
    private native int nativeAudioMix(short[] outStereo, int numFrames);
    private native void nativeShutdown();

    private File romFile;
    private File saveFile;
    private TextView statusView;
    private Button pickBtn;
    private GameView gameView;

    // Active-high bitmasks from physical gamepad & virtual touch buttons
    private volatile int padLoMask = 0;   // bits 0..9: A,B,Sel,Start,Right,Left,Up,Down,R,L
    private volatile int padXyMask = 0;   // bits 10..11: X,Y
    private volatile boolean physSouthDown = false; // Physical South (Xbox A / PS Cross / Switch B)
    private volatile boolean physEastDown = false;  // Physical East  (Xbox B / PS Circle / Switch A)
    private volatile boolean physWestDown = false;  // Physical West  (Xbox X / PS Square / Switch Y)
    private volatile boolean physNorthDown = false; // Physical North (Xbox Y / PS Triangle / Switch X)
    private volatile int padCheckSeenMask = 0;      // Live controller diamond check in Options
    private volatile int vpadLoMask = 0;
    private volatile int vpadXyMask = 0;
    private volatile int analogLx = 0;
    private volatile boolean physL2KeyDown = false;
    private volatile boolean physL2AxisDown = false;
    private volatile int analogLy = 0;
    private volatile int analogRx = 0;
    private volatile int touchX = 0;
    private volatile int touchY = 0;
    private volatile int touchDown = 0;
    private volatile boolean showOverlay = true;
    private volatile boolean hasPhysicalGamepad = false;
    private volatile boolean singleScreen = true;
    private volatile int aspectMode = 0; // 0=Fit to Device, 1=4:3 (DS), 2=5:3 (RG DS), 3=16:10, 4=16:9, 5=21:9
    private volatile SecondaryScreenPresentation secondaryPres = null;
    private volatile boolean singleSwapped = false;
    private volatile int controllerStyle = 0; // 0=Auto, 1=Xbox, 2=PlayStation, 3=Switch, 4=Positional (N/S/E/W)
    private volatile boolean confirmSouth = true; // true = Western (South = Confirm + Interact), false = Japanese (East = Confirm + Interact)
    private volatile boolean liveMenuWalk = false; // true = PSO/PSU-style analog walk while navigating open menus with D-Pad
    private volatile boolean camAutoFollow = true; // true = classic auto-follow behind movement, false = free manual camera
    private volatile int camRstickSens = 100;      // 50..200% right-stick horizontal camera orbit speed
    private volatile boolean skipIntro = false;
    private volatile boolean skipIntroDone = false;
    private volatile boolean showFps = false;
    private volatile int fpsMode = 60;
    private volatile int gpuBackend = 0;       // 0=Auto, 7=GLES3, 3=Vulkan, 6=Software
    private volatile int pendingGpuBackend = 0;
    private volatile int activeGpuBackend = 7; // Updated from nativeSetRenderer() on game thread
    private volatile int psoInfoPage = 0;
    private volatile int optCursor = 0;
    private volatile int optExitFrames = 0;
    private volatile boolean inGameOptions = false; // Opened from Start Menu (GS 1 HUD[1])
    private volatile int pulseLoMask = 0;
    private volatile int pulseXyMask = 0;
    private volatile int pulseFrames = 0;
    private volatile int curGs = -1;
    private volatile int curHudId = -1;
    private volatile int optStickPrev = 0;

    private static int detectGamepadVendorStyle() {
        int[] ids = InputDevice.getDeviceIds();
        for (int id : ids) {
            InputDevice dev = InputDevice.getDevice(id);
            if (dev == null) continue;
            int src = dev.getSources();
            if (((src & InputDevice.SOURCE_GAMEPAD) == InputDevice.SOURCE_GAMEPAD)
                    || ((src & InputDevice.SOURCE_JOYSTICK) == InputDevice.SOURCE_JOYSTICK)) {
                String n = dev.getName();
                if (n != null) {
                    String lo = n.toLowerCase(Locale.US);
                    if (lo.contains("switch") || lo.contains("nintendo") || lo.contains("joy-con") || lo.contains("pro controller")) {
                        return 3; // Switch
                    }
                    if (lo.contains("dualshock") || lo.contains("dualsense") || lo.contains("playstation")
                            || lo.contains("ps4") || lo.contains("ps5") || lo.contains("wireless controller")) {
                        return 2; // PlayStation
                    }
                }
                return 1; // Xbox / XInput default
            }
        }
        return 0; // None detected
    }

    private int resolvePromptStyle() {
        if (controllerStyle >= 1 && controllerStyle <= 4) return controllerStyle;
        int det = detectGamepadVendorStyle();
        return det > 0 ? det : 1;
    }

    private static String ctrlStyleLabel(int c) {
        if (c == 1) return "Xbox";
        if (c == 2) return "PlayStation";
        if (c == 3) return "Switch";
        if (c == 4) return "Positional (N/S/E/W)";
        return "Auto-Detect";
    }

    private static boolean detectPhysicalGamepad() {
        return detectGamepadVendorStyle() != 0;
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        hideSystemUi();

        SharedPreferences prefs = getSharedPreferences("psz_prefs", MODE_PRIVATE);
        singleScreen = prefs.getBoolean("single_screen", true);
        aspectMode = prefs.getInt("aspect_mode", 0);
        controllerStyle = prefs.getInt("controller_style", 0);
        int detectedStyle = detectGamepadVendorStyle();
        hasPhysicalGamepad = (detectedStyle != 0);
        if (prefs.contains("confirm_south")) {
            confirmSouth = prefs.getBoolean("confirm_south", true);
        } else {
            confirmSouth = (detectedStyle != 3); // Switch -> East confirm; Xbox/PS/Touch -> South confirm
        }
        liveMenuWalk = prefs.getBoolean("live_menu_walk", true);
        camAutoFollow = prefs.getBoolean("cam_auto_follow", true);
        camRstickSens = prefs.getInt("cam_rstick_sens", 100);
        if (camRstickSens < 50 || camRstickSens > 200) camRstickSens = 100;
        skipIntro = prefs.getBoolean("skip_intro", false);
        showFps = prefs.getBoolean("show_fps", false);
        fpsMode = prefs.getInt("fps_mode", 60);
        gpuBackend = prefs.getInt("gpu_backend", 0);
        pendingGpuBackend = gpuBackend;
        showOverlay = !hasPhysicalGamepad;

        romFile = new File(getFilesDir(), "psz-us.nds");
        /* Store saves in external app data {data}/saves/ so RecompLauncher auto-detects
         * psz_save.sav + psz_save_ext.sav for backup & cloud sync (#81). Migrate any legacy
         * internal saves transparently so existing players never lose progress. */
        File extDir = getExternalFilesDir(null);
        File saveDir = (extDir != null) ? new File(extDir, "saves") : new File(getFilesDir(), "saves");
        if (!saveDir.isDirectory()) saveDir.mkdirs();
        saveFile = new File(saveDir, "psz_save.sav");
        if (!saveFile.isFile()) {
            File[] legacyCandidates = {
                new File(getFilesDir(), "psz_save.sav"),
                extDir != null ? new File(extDir, "psz_save.sav") : null
            };
            for (File cand : legacyCandidates) {
                if (cand != null && cand.isFile() && cand.length() > 0) {
                    try {
                        copyFile(cand, saveFile);
                        File candExt = new File(cand.getParentFile(), "psz_save_ext.sav");
                        File dstExt  = new File(saveDir, "psz_save_ext.sav");
                        if (candExt.isFile() && candExt.length() > 0 && !dstExt.isFile()) {
                            copyFile(candExt, dstExt);
                        }
                        break;
                    } catch (Exception ignored) {}
                }
            }
        }
        if (!romFile.isFile() || romFile.length() < 0x100000) {
            if (extDir != null) {
                File extRom = new File(extDir, "psz-us.nds");
                if (!extRom.isFile() || extRom.length() < 0x100000) {
                    extRom = new File(extDir, "Phantasy Star 0 (USA).nds");
                }
                if (extRom.isFile() && extRom.length() >= 0x100000) {
                    romFile = extRom;
                }
            }
        }

        if (romFile.isFile() && romFile.length() >= 0x100000) {
            startGame();
        } else {
            showSetupUi("Select your legally obtained Phantasy Star 0 (USA).nds ROM (game code C24E).\n"
                    + "It will be verified and stored inside the app so future launches boot straight in.");
        }
    }

    private static void copyFile(File src, File dst) throws Exception {
        File parent = dst.getParentFile();
        if (parent != null && !parent.isDirectory()) parent.mkdirs();
        try (InputStream in = new FileInputStream(src);
             OutputStream out = new FileOutputStream(dst)) {
            byte[] buf = new byte[8192];
            int n;
            while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
            out.flush();
        }
    }

    private void savePrefs() {
        getSharedPreferences("psz_prefs", MODE_PRIVATE).edit()
                .putBoolean("single_screen", singleScreen)
                .putInt("aspect_mode", aspectMode)
                .putInt("controller_style", controllerStyle)
                .putBoolean("confirm_south", confirmSouth)
                .putBoolean("live_menu_walk", liveMenuWalk)
                .putBoolean("cam_auto_follow", camAutoFollow)
                .putInt("cam_rstick_sens", camRstickSens)
                .putBoolean("skip_intro", skipIntro)
                .putBoolean("show_fps", showFps)
                .putInt("fps_mode", fpsMode)
                .putInt("gpu_backend", gpuBackend)
                .apply();
    }

    private void hideSystemUi() {
        View decor = getWindow().getDecorView();
        decor.setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                        | View.SYSTEM_UI_FLAG_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
    }

    private void syncSecondaryDisplay() {
        runOnUiThread(() -> {
            if (singleScreen || isFinishing()) {
                if (secondaryPres != null) {
                    try { secondaryPres.dismiss(); } catch (Exception ignored) {}
                    secondaryPres = null;
                }
                return;
            }
            DisplayManager dm = (DisplayManager) getSystemService(Context.DISPLAY_SERVICE);
            Display[] presDisplays = (dm != null) ? dm.getDisplays(DisplayManager.DISPLAY_CATEGORY_PRESENTATION) : null;
            if (presDisplays != null && presDisplays.length > 0) {
                Display target = presDisplays[0];
                if (secondaryPres == null || secondaryPres.getDisplay().getDisplayId() != target.getDisplayId()) {
                    if (secondaryPres != null) {
                        try { secondaryPres.dismiss(); } catch (Exception ignored) {}
                    }
                    try {
                        SecondaryScreenPresentation p = new SecondaryScreenPresentation(MainActivity.this, target);
                        p.show();
                        secondaryPres = p;
                    } catch (Exception ignored) {
                        secondaryPres = null;
                    }
                }
            } else if (secondaryPres != null) {
                try { secondaryPres.dismiss(); } catch (Exception ignored) {}
                secondaryPres = null;
            }
        });
    }

    private final class SecondaryScreenPresentation extends Presentation {
        private SurfaceView botSurface;
        private volatile boolean botReady = false;
        private final Rect botDrawRect = new Rect();
        private final Paint botPaint = new Paint();
        {
            botPaint.setFilterBitmap(false);
        }

        SecondaryScreenPresentation(Context ctx, Display display) {
            super(ctx, display);
        }

        @Override
        protected void onCreate(Bundle savedInstanceState) {
            super.onCreate(savedInstanceState);
            botSurface = new SurfaceView(getContext()) {
                @Override
                public boolean onTouchEvent(MotionEvent e) {
                    int act = e.getActionMasked();
                    if (act == MotionEvent.ACTION_UP || act == MotionEvent.ACTION_CANCEL) {
                        touchDown = 0;
                        return true;
                    }
                    if (botDrawRect.width() > 0 && botDrawRect.height() > 0) {
                        float x = e.getX(), y = e.getY();
                        if (botDrawRect.contains((int) x, (int) y)) {
                            touchX = Math.max(0, Math.min(255, (int) (((x - botDrawRect.left) * DS_W) / botDrawRect.width())));
                            touchY = Math.max(0, Math.min(191, (int) (((y - botDrawRect.top) * DS_H) / botDrawRect.height())));
                            touchDown = 1;
                            return true;
                        }
                    }
                    touchDown = 0;
                    return true;
                }
            };
            botSurface.getHolder().addCallback(new SurfaceHolder.Callback() {
                @Override public void surfaceCreated(SurfaceHolder h) { botReady = true; }
                @Override public void surfaceChanged(SurfaceHolder h, int f, int w, int ht) { botReady = true; }
                @Override public void surfaceDestroyed(SurfaceHolder h) { botReady = false; }
            });
            setContentView(botSurface);
        }

        void drawBottomBitmap(Bitmap bmp) {
            if (!botReady || botSurface == null || bmp == null) return;
            SurfaceHolder h = botSurface.getHolder();
            Canvas c = (Build.VERSION.SDK_INT >= 26) ? h.lockHardwareCanvas() : h.lockCanvas();
            if (c == null) return;
            try {
                int w = c.getWidth(), ht = c.getHeight();
                c.drawColor(Color.rgb(11, 15, 24));
                int bw = w;
                int bh = (int) (bw * (DS_H / (float) DS_W));
                if (bh > ht) { bh = ht; bw = (int) (bh * (DS_W / (float) DS_H)); }
                int x0 = (w - bw) / 2;
                int y0 = (ht - bh) / 2;
                botDrawRect.set(x0, y0, x0 + bw, y0 + bh);
                c.drawBitmap(bmp, null, botDrawRect, botPaint);
            } finally {
                h.unlockCanvasAndPost(c);
            }
        }
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (gameView != null) gameView.setAudioPaused(false);
        syncSecondaryDisplay();
    }

    @Override
    protected void onPause() {
        if (secondaryPres != null) {
            try { secondaryPres.dismiss(); } catch (Exception ignored) {}
            secondaryPres = null;
        }
        if (gameView != null) gameView.setAudioPaused(true);
        super.onPause();
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) hideSystemUi();
    }

    private void showSetupUi(String msg) {
        gameView = null;
        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setGravity(Gravity.CENTER);
        root.setBackgroundColor(Color.rgb(11, 15, 24));
        int pad = (int) (20 * getResources().getDisplayMetrics().density);
        root.setPadding(pad, pad, pad, pad);

        TextView title = new TextView(this);
        title.setText("Phantasy Star Zero");
        title.setTextColor(Color.WHITE);
        title.setTextSize(26f);
        title.setGravity(Gravity.CENTER);
        root.addView(title);

        statusView = new TextView(this);
        statusView.setText(msg);
        statusView.setTextColor(Color.rgb(180, 200, 225));
        statusView.setTextSize(14f);
        statusView.setGravity(Gravity.CENTER);
        statusView.setPadding(0, pad / 3, 0, pad / 2);
        root.addView(statusView);

        Button modeBtn = new Button(this);
        modeBtn.setText(singleScreen ? "Screen Mode: Single-Screen (Default)"
                                     : "Screen Mode: Dual-Screen (RG DS / Thor / Duo)");
        modeBtn.setOnClickListener(v -> {
            singleScreen = !singleScreen;
            savePrefs();
            syncSecondaryDisplay();
            modeBtn.setText(singleScreen ? "Screen Mode: Single-Screen (Default)"
                                         : "Screen Mode: Dual-Screen (RG DS / Thor / Duo)");
        });
        root.addView(modeBtn);

        Button aspectSetupBtn = new Button(this);
        aspectSetupBtn.setText("Aspect Ratio: " + ASPECT_LABELS[aspectMode % ASPECT_LABELS.length]);
        aspectSetupBtn.setOnClickListener(v -> {
            aspectMode = (aspectMode + 1) % ASPECT_LABELS.length;
            savePrefs();
            aspectSetupBtn.setText("Aspect Ratio: " + ASPECT_LABELS[aspectMode]);
        });
        root.addView(aspectSetupBtn);

        Button confirmBtn = new Button(this);
        confirmBtn.setText(confirmSouth ? "Confirm Button: South (Xbox A)" : "Confirm Button: East (Nintendo A)");
        confirmBtn.setOnClickListener(v -> {
            confirmSouth = !confirmSouth;
            savePrefs();
            confirmBtn.setText(confirmSouth ? "Confirm Button: South (Xbox A)" : "Confirm Button: East (Nintendo A)");
        });
        root.addView(confirmBtn);

        pickBtn = new Button(this);
        pickBtn.setText("Choose Phantasy Star 0 (USA).nds");
        pickBtn.setOnClickListener(v -> launchRomPicker());
        root.addView(pickBtn);

        Button importBtn = new Button(this);
        importBtn.setText("Import Existing Save (psz_save.sav)");
        importBtn.setOnClickListener(v -> launchImportSave());
        root.addView(importBtn);

        setContentView(root);
    }

    private void launchRomPicker() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        startActivityForResult(intent, REQ_PICK_ROM);
    }

    private void launchExportSave() {
        if (saveFile == null || !saveFile.isFile() || saveFile.length() == 0) {
            runOnUiThread(() -> Toast.makeText(this, "No psz_save.sav found to export yet.", Toast.LENGTH_SHORT).show());
            return;
        }
        Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("application/octet-stream");
        intent.putExtra(Intent.EXTRA_TITLE, "psz_save.sav");
        startActivityForResult(intent, REQ_EXPORT_SAVE);
    }

    private void launchImportSave() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        startActivityForResult(intent, REQ_IMPORT_SAVE);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (resultCode != RESULT_OK || data == null) return;
        Uri uri = data.getData();
        if (uri == null) return;

        if (requestCode == REQ_EXPORT_SAVE) {
            new Thread(() -> {
                try (InputStream in = new FileInputStream(saveFile);
                     OutputStream out = getContentResolver().openOutputStream(uri)) {
                    if (out == null) throw new Exception("Could not open export destination.");
                    byte[] buf = new byte[16384];
                    int n;
                    while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
                    runOnUiThread(() -> Toast.makeText(this, "Exported psz_save.sav!", Toast.LENGTH_SHORT).show());
                } catch (Exception e) {
                    String err = e.getMessage() != null ? e.getMessage() : e.toString();
                    runOnUiThread(() -> Toast.makeText(this, "Export failed: " + err, Toast.LENGTH_LONG).show());
                }
            }).start();
            return;
        }
        if (requestCode == REQ_IMPORT_SAVE) {
            new Thread(() -> {
                File tmp = new File(getFilesDir(), "psz_save.sav.tmp");
                try (InputStream in = getContentResolver().openInputStream(uri);
                     FileOutputStream out = new FileOutputStream(tmp)) {
                    if (in == null) throw new Exception("Could not open selected save file.");
                    byte[] buf = new byte[16384];
                    long total = 0;
                    int n;
                    while ((n = in.read(buf)) > 0) {
                        out.write(buf, 0, n);
                        total += n;
                        if (total > 512 * 1024) throw new Exception("File too large for DS save (max 512 KB).");
                    }
                    if (total < 1024) throw new Exception("File too small to be a PSZ save (" + total + " bytes).");
                } catch (Exception e) {
                    if (tmp.exists()) tmp.delete();
                    String err = e.getMessage() != null ? e.getMessage() : e.toString();
                    runOnUiThread(() -> Toast.makeText(this, "Import failed: " + err, Toast.LENGTH_LONG).show());
                    return;
                }
                if (saveFile.exists()) saveFile.delete();
                if (!tmp.renameTo(saveFile)) {
                    runOnUiThread(() -> Toast.makeText(this, "Import failed: could not replace save.", Toast.LENGTH_LONG).show());
                    return;
                }
                runOnUiThread(() -> Toast.makeText(this, "Imported psz_save.sav! Restart app to reload if in-game.", Toast.LENGTH_LONG).show());
            }).start();
            return;
        }
        if (requestCode != REQ_PICK_ROM) return;

        if (pickBtn != null) pickBtn.setEnabled(false);
        if (statusView != null) statusView.setText("Verifying & copying ROM...");

        new Thread(() -> {
            File tmp = new File(getFilesDir(), "psz-us.nds.tmp");
            try (InputStream in = getContentResolver().openInputStream(uri)) {
                if (in == null) throw new Exception("Could not open selected file.");
                byte[] hdr = new byte[0x170];
                int got = 0;
                while (got < hdr.length) {
                    int n = in.read(hdr, got, hdr.length - got);
                    if (n < 0) break;
                    got += n;
                }
                if (got < 0x170) throw new Exception("File is too small to be a Nintendo DS ROM.");
                String code = new String(hdr, 0x0c, 4, "US-ASCII");
                if (!"C24E".equals(code)) {
                    if ("C24P".equals(code)) {
                        throw new Exception("Detected European ROM (C24P). This port requires the USA release (C24E).");
                    } else if ("C24J".equals(code)) {
                        throw new Exception("Detected Japanese ROM (C24J). This port requires the USA release (C24E).");
                    }
                    throw new Exception("Unsupported ROM (game code '" + code + "'). Requires Phantasy Star 0 (USA) [C24E].");
                }
                try (FileOutputStream out = new FileOutputStream(tmp)) {
                    out.write(hdr, 0, got);
                    byte[] buf = new byte[256 * 1024];
                    long total = got;
                    int n;
                    while ((n = in.read(buf)) > 0) {
                        out.write(buf, 0, n);
                        total += n;
                    }
                    if (total < 0x100000) throw new Exception("ROM file is truncated (" + total + " bytes).");
                }
                if (romFile.exists()) romFile.delete();
                if (!tmp.renameTo(romFile)) throw new Exception("Failed to finalize ROM copy.");
                runOnUiThread(this::startGame);
            } catch (Exception e) {
                if (tmp.exists()) tmp.delete();
                String err = e.getMessage() != null ? e.getMessage() : e.toString();
                runOnUiThread(() -> {
                    if (statusView != null) statusView.setText("Error: " + err);
                    if (pickBtn != null) pickBtn.setEnabled(true);
                });
            }
        }).start();
    }

    private void startGame() {
        gameView = new GameView(this);
        setContentView(gameView);
    }

    @Override
    protected void onDestroy() {
        if (gameView != null) gameView.stopLoop();
        nativeShutdown();
        super.onDestroy();
    }

    private static String gpuBackendLabel(int b) {
        if (b == 7) return "OpenGL ES 3.0";
        if (b == 3) return "Vulkan";
        if (b == 6) return "Software (CPU)";
        return "Auto (GLES 3.0)";
    }

    private static String gpuActiveTag(int b) {
        if (b == 3) return "VK";
        if (b == 7) return "GLES3";
        return "CPU";
    }

    private static final int OPT_ROW_COUNT = 12;

    private void triggerOptionRow(int row, boolean isAccept) {
        if (row == 0) {
            if (gameView != null) gameView.cycleResScale();
        } else if (row == 1) {
            fpsMode = (fpsMode >= 60) ? 30 : 60;
            nativeSetFpsMode(fpsMode);
            savePrefs();
        } else if (row == 2) {
            final int[] opts = {0, 7, 3, 6};
            int idx = 0;
            for (int i = 0; i < opts.length; i++) if (opts[i] == gpuBackend) { idx = i; break; }
            gpuBackend = opts[(idx + 1) % opts.length];
            pendingGpuBackend = gpuBackend;
            savePrefs();
        } else if (row == 3) {
            controllerStyle = (controllerStyle + 1) % 5;
            if (controllerStyle == 3) confirmSouth = false;
            else if (controllerStyle == 1 || controllerStyle == 2) confirmSouth = true;
            nativeSetControlOpts(confirmSouth ? 1 : 0, liveMenuWalk ? 1 : 0);
            savePrefs();
        } else if (row == 4) {
            confirmSouth = !confirmSouth;
            nativeSetControlOpts(confirmSouth ? 1 : 0, liveMenuWalk ? 1 : 0);
            savePrefs();
        } else if (row == 5) {
            liveMenuWalk = !liveMenuWalk;
            nativeSetControlOpts(confirmSouth ? 1 : 0, liveMenuWalk ? 1 : 0);
            savePrefs();
        } else if (row == 6) {
            camAutoFollow = !camAutoFollow;
            nativeSetCameraOpts(camAutoFollow ? 1 : 0, camRstickSens);
            nativeSetControlOpts(confirmSouth ? 1 : 0, liveMenuWalk ? 1 : 0);
            savePrefs();
        } else if (row == 7) {
            final int[] speeds = {50, 75, 100, 125, 150, 200};
            int idx = 2;
            for (int i = 0; i < speeds.length; i++) if (speeds[i] == camRstickSens) { idx = i; break; }
            camRstickSens = speeds[(idx + 1) % speeds.length];
            nativeSetCameraOpts(camAutoFollow ? 1 : 0, camRstickSens);
            nativeSetControlOpts(confirmSouth ? 1 : 0, liveMenuWalk ? 1 : 0);
            savePrefs();
        } else if (row == 8) {
            skipIntro = !skipIntro;
            savePrefs();
        } else if (row == 9) {
            showFps = !showFps;
            savePrefs();
        } else if (row == 10) {
            showOverlay = !showOverlay;
        } else if (row == 11 && isAccept) {
            if (inGameOptions) {
                inGameOptions = false;
            } else {
                optExitFrames = 6;
            }
        }
    }

    // Physical Gamepad / Keyboard mapping
    private boolean handleKey(int keyCode, boolean down, int repeatCount) {
        boolean optionsOpen = singleScreen && !singleSwapped && (curGs == 10 || inGameOptions);
        if (down && repeatCount == 0 && singleScreen && !singleSwapped) {
            // Native Android Options menu (GS 10 or in-game Start Menu Settings)
            if (optionsOpen) {
                boolean isAccept = confirmSouth
                        ? (keyCode == KeyEvent.KEYCODE_BUTTON_A || keyCode == KeyEvent.KEYCODE_Z || keyCode == KeyEvent.KEYCODE_ENTER)
                        : (keyCode == KeyEvent.KEYCODE_BUTTON_B || keyCode == KeyEvent.KEYCODE_Z || keyCode == KeyEvent.KEYCODE_ENTER);
                boolean isCancel = confirmSouth
                        ? (keyCode == KeyEvent.KEYCODE_BUTTON_B || keyCode == KeyEvent.KEYCODE_X || keyCode == KeyEvent.KEYCODE_BACK)
                        : (keyCode == KeyEvent.KEYCODE_BUTTON_A || keyCode == KeyEvent.KEYCODE_X || keyCode == KeyEvent.KEYCODE_BACK);
                if (keyCode == KeyEvent.KEYCODE_DPAD_UP) { optCursor = (optCursor + OPT_ROW_COUNT - 1) % OPT_ROW_COUNT; return true; }
                if (keyCode == KeyEvent.KEYCODE_DPAD_DOWN) { optCursor = (optCursor + 1) % OPT_ROW_COUNT; return true; }
                if (keyCode == KeyEvent.KEYCODE_DPAD_LEFT || keyCode == KeyEvent.KEYCODE_DPAD_RIGHT || isAccept) {
                    triggerOptionRow(optCursor, isAccept);
                    return true;
                }
                if (isCancel || (inGameOptions && (keyCode == KeyEvent.KEYCODE_BUTTON_Y || keyCode == KeyEvent.KEYCODE_BUTTON_START))) {
                    if (inGameOptions) inGameOptions = false;
                    else optExitFrames = 6;
                    return true;
                }
            }
            // Info Panel page cycle + Port Settings shortcut on PSO Start Menu (GS 1 HUD[1])
            if (curGs == 1 && curHudId == 1) {
                if (keyCode == KeyEvent.KEYCODE_BUTTON_L1 || keyCode == KeyEvent.KEYCODE_Q) {
                    psoInfoPage = (psoInfoPage + 3) & 3;
                } else if (keyCode == KeyEvent.KEYCODE_BUTTON_R1 || keyCode == KeyEvent.KEYCODE_W) {
                    psoInfoPage = (psoInfoPage + 1) & 3;
                } else if (keyCode == KeyEvent.KEYCODE_BUTTON_Y || keyCode == KeyEvent.KEYCODE_S) {
                    inGameOptions = true;
                    optCursor = 0;
                    return true;
                }
            }
            // R3 toggles swapped bottom screen view on physical controllers
            if (keyCode == KeyEvent.KEYCODE_BUTTON_THUMBR) {
                singleSwapped = !singleSwapped;
                return true;
            }
        }
        if (optionsOpen) {
            // Update live controller alignment diamond state during Options
            if (keyCode == KeyEvent.KEYCODE_BUTTON_X) { physWestDown = down; if (down) padCheckSeenMask |= 1; return true; }
            if (keyCode == KeyEvent.KEYCODE_BUTTON_A) { physSouthDown = down; if (down) padCheckSeenMask |= 2; }
            if (keyCode == KeyEvent.KEYCODE_BUTTON_B) { physEastDown = down; if (down) padCheckSeenMask |= 4; }
            if (keyCode == KeyEvent.KEYCODE_BUTTON_Y) { physNorthDown = down; if (down) padCheckSeenMask |= 8; }
            // Swallow key-up in Options so DS never gets stray confirm presses
            if (keyCode == KeyEvent.KEYCODE_BUTTON_A || keyCode == KeyEvent.KEYCODE_BUTTON_B
                    || keyCode == KeyEvent.KEYCODE_BUTTON_Y || keyCode == KeyEvent.KEYCODE_BUTTON_START
                    || keyCode == KeyEvent.KEYCODE_DPAD_UP || keyCode == KeyEvent.KEYCODE_DPAD_DOWN
                    || keyCode == KeyEvent.KEYCODE_DPAD_LEFT || keyCode == KeyEvent.KEYCODE_DPAD_RIGHT
                    || keyCode == KeyEvent.KEYCODE_Z || keyCode == KeyEvent.KEYCODE_X) {
                return true;
            }
        }
        if (keyCode == KeyEvent.KEYCODE_BUTTON_X) physWestDown = down;
        if (keyCode == KeyEvent.KEYCODE_BUTTON_Y) physNorthDown = down;

        if (keyCode == KeyEvent.KEYCODE_BUTTON_L2 || keyCode == KeyEvent.KEYCODE_SHIFT_LEFT) {
            if (down) { hasPhysicalGamepad = true; showOverlay = false; }
            physL2KeyDown = down;
            return true;
        }
        if (keyCode == KeyEvent.KEYCODE_BUTTON_A) {
            if (down) { hasPhysicalGamepad = true; showOverlay = false; }
            physSouthDown = down;
            return true;
        }
        if (keyCode == KeyEvent.KEYCODE_BUTTON_B) {
            if (down) { hasPhysicalGamepad = true; showOverlay = false; }
            physEastDown = down;
            return true;
        }

        int lo = 0, xy = 0;
        switch (keyCode) {
            case KeyEvent.KEYCODE_Z:            lo = 1 << 0; break;
            case KeyEvent.KEYCODE_X:            lo = 1 << 1; break;
            case KeyEvent.KEYCODE_BUTTON_SELECT:
            case KeyEvent.KEYCODE_SHIFT_RIGHT:  lo = 1 << 2; break;
            case KeyEvent.KEYCODE_BUTTON_START:
            case KeyEvent.KEYCODE_ENTER:        lo = 1 << 3; break;
            case KeyEvent.KEYCODE_DPAD_RIGHT:   lo = 1 << 4; break;
            case KeyEvent.KEYCODE_DPAD_LEFT:    lo = 1 << 5; break;
            case KeyEvent.KEYCODE_DPAD_UP:      lo = 1 << 6; break;
            case KeyEvent.KEYCODE_DPAD_DOWN:    lo = 1 << 7; break;
            case KeyEvent.KEYCODE_BUTTON_R1:
            case KeyEvent.KEYCODE_W:            lo = 1 << 8; break;
            case KeyEvent.KEYCODE_BUTTON_L1:
            case KeyEvent.KEYCODE_Q:            lo = 1 << 9; break;
            case KeyEvent.KEYCODE_BUTTON_Y:
            case KeyEvent.KEYCODE_S:            xy = 1 << 10; break;
            case KeyEvent.KEYCODE_BUTTON_X:
            case KeyEvent.KEYCODE_A:            xy = 1 << 11; break;
            default: return false;
        }
        if (down) {
            hasPhysicalGamepad = true;
            showOverlay = false;
            padLoMask |= lo;
            padXyMask |= xy;
        } else {
            padLoMask &= ~lo;
            padXyMask &= ~xy;
        }
        return true;
    }

    @Override
    public boolean dispatchKeyEvent(KeyEvent event) {
        if (gameView != null) {
            int act = event.getAction();
            if (act == KeyEvent.ACTION_DOWN || act == KeyEvent.ACTION_UP) {
                if (handleKey(event.getKeyCode(), act == KeyEvent.ACTION_DOWN, event.getRepeatCount())) return true;
            }
        }
        return super.dispatchKeyEvent(event);
    }

    @Override
    public boolean dispatchGenericMotionEvent(MotionEvent event) {
        if (gameView != null && (event.getSource() & InputDevice.SOURCE_JOYSTICK) != 0
                && event.getAction() == MotionEvent.ACTION_MOVE) {
            hasPhysicalGamepad = true;
            showOverlay = false;
            float lx = event.getAxisValue(MotionEvent.AXIS_X);
            float ly = event.getAxisValue(MotionEvent.AXIS_Y);
            float rx = event.getAxisValue(MotionEvent.AXIS_Z);
            if (Math.abs(rx) < 0.05f) rx = event.getAxisValue(MotionEvent.AXIS_RX);
            float hx = event.getAxisValue(MotionEvent.AXIS_HAT_X);
            float hy = event.getAxisValue(MotionEvent.AXIS_HAT_Y);
            float ltrig = Math.max(event.getAxisValue(MotionEvent.AXIS_LTRIGGER),
                                   event.getAxisValue(MotionEvent.AXIS_BRAKE));
            physL2AxisDown = (ltrig > 0.4f);

            // Stick navigation inside Android native Options (GS 10 or in-game Start Menu Settings)
            if (singleScreen && !singleSwapped && (curGs == 10 || inGameOptions)) {
                int sdir = 0;
                if (ly < -0.5f || hy < -0.5f) sdir |= 1;
                if (ly >  0.5f || hy >  0.5f) sdir |= 2;
                if (lx < -0.5f || hx < -0.5f) sdir |= 4;
                if (lx >  0.5f || hx >  0.5f) sdir |= 8;
                int snew = sdir & ~optStickPrev;
                optStickPrev = sdir;
                if ((snew & 1) != 0) optCursor = (optCursor + OPT_ROW_COUNT - 1) % OPT_ROW_COUNT;
                if ((snew & 2) != 0) optCursor = (optCursor + 1) % OPT_ROW_COUNT;
                if ((snew & (4 | 8)) != 0) triggerOptionRow(optCursor, false);
                analogLx = 0; analogLy = 0; analogRx = 0;
                padLoMask &= ~0x00f0;
                return true;
            }
            optStickPrev = 0;

            int ilx = Math.max(-127, Math.min(127, Math.round(lx * 127.0f)));
            int ily = Math.max(-127, Math.min(127, Math.round(ly * 127.0f)));
            int irx = Math.max(-127, Math.min(127, Math.round(rx * 127.0f)));
            boolean hatActive = (Math.abs(hx) > 0.5f || Math.abs(hy) > 0.5f);
            boolean inFreeRoam = (curGs == 1 && curHudId <= 0 && !singleSwapped);
            boolean liveWalkMenu = (liveMenuWalk && !singleSwapped && curGs == 1 &&
                    (curHudId == 1 || curHudId == 3 || curHudId == 4 || curHudId == 5 || curHudId == 6 ||
                     curHudId == 8 || curHudId == 9 || curHudId == 11 || curHudId == 13 || curHudId == 17));
            if (inFreeRoam) {
                if (!hatActive && (ilx * ilx + ily * ily) >= 26 * 26) {
                    analogLx = ilx;
                    analogLy = ily;
                } else {
                    analogLx = 0;
                    analogLy = 0;
                }
                analogRx = (Math.abs(irx) >= 24) ? irx : 0;
                int dpad = 0;
                if (hx >  0.5f) dpad |= (1 << 4);
                if (hx < -0.5f) dpad |= (1 << 5);
                if (hy < -0.5f) dpad |= (1 << 6);
                if (hy >  0.5f) dpad |= (1 << 7);
                if (dpad == 0 && (analogLx != 0 || analogLy != 0)) dpad = (1 << 6);
                padLoMask = (padLoMask & ~0x00f0) | dpad;
            } else if (liveWalkMenu) {
                // #69 PSO/PSU-style Live Menu Walk: Left Stick walks character, D-Pad navigates open menu!
                if ((ilx * ilx + ily * ily) >= 26 * 26) {
                    analogLx = ilx;
                    analogLy = ily;
                } else {
                    analogLx = 0;
                    analogLy = 0;
                }
                analogRx = (Math.abs(irx) >= 24) ? irx : 0;
                int dpad = 0;
                if (hx >  0.5f) dpad |= (1 << 4);
                if (hx < -0.5f) dpad |= (1 << 5);
                if (hy < -0.5f) dpad |= (1 << 6);
                if (hy >  0.5f) dpad |= (1 << 7);
                padLoMask = (padLoMask & ~0x00f0) | dpad;
            } else {
                analogLx = 0; analogLy = 0; analogRx = 0;
                int dpad = 0;
                if (hx >  0.5f) dpad |= (1 << 4);
                if (hx < -0.5f) dpad |= (1 << 5);
                if (hy < -0.5f) dpad |= (1 << 6);
                if (hy >  0.5f) dpad |= (1 << 7);
                if (dpad == 0 && (ilx * ilx + ily * ily) >= 52 * 52) {
                    if (Math.abs(ilx) > Math.abs(ily)) {
                        dpad |= (ilx > 0) ? (1 << 4) : (1 << 5);
                    } else {
                        dpad |= (ily < 0) ? (1 << 6) : (1 << 7);
                    }
                }
                padLoMask = (padLoMask & ~0x00f0) | dpad;
            }
            return true;
        }
        return super.dispatchGenericMotionEvent(event);
    }

    private static String readCstr(byte[] buf, int off, int maxLen) {
        int end = off;
        int lim = Math.min(buf.length, off + maxLen);
        while (end < lim && buf[end] != 0) end++;
        if (end <= off) return "";
        return new String(buf, off, end - off, StandardCharsets.UTF_8);
    }

    private static String actionLabel(int id) {
        if (id == 0 || id == 4) return "DODGE";
        if (id == 1) return "ATTACK";
        if (id == 2) return "HEAVY";
        if (id == 3) return "PA";
        if (id == 5 || id == 6) return "FOIE";
        if (id == 7 || id == 8) return "BARTA";
        if (id == 9 || id == 10) return "ZONDE";
        if (id == 11 || id == 12) return "GRANTS";
        if (id == 13 || id == 14) return "MEGID";
        if (id == 15 || id == 16) return "RESTA";
        if (id == 17 || id == 18) return "ANTI";
        if (id == 19 || id == 20) return "SHIFTA";
        if (id == 21 || id == 22) return "DEBAND";
        if (id == 23 || id == 24) return "JELLEN";
        if (id == 25 || id == 26) return "ZALURE";
        if (id == 27) return "MONOMATE";
        if (id == 28) return "DIMATE";
        if (id == 29) return "TRIMATE";
        if (id == 30) return "MONOFLUID";
        if (id == 31) return "DIFLUID";
        if (id == 32) return "TRIFLUID";
        if (id >= 33 && id <= 35) return "ATOMIZER";
        if (id == 36) return "TELEPIPE";
        if (id >= 37 && id <= 41) return "TRAP";
        return "---";
    }

    private static String hudSubLabel(int hudId) {
        switch (hudId) {
            case 3:  return "Palette";
            case 4:  return "Items";
            case 5:  return "Equip";
            case 6:  return "Mags";
            case 7:  return "Revive";
            case 8:  return "Quest Info";
            case 9:  return "Quest";
            case 11: return "Techniques";
            case 12: return "Save";
            case 13: return "System";
            case 17: return "Party";
            case 18: return "Event";
            default: return "Menu";
        }
    }

    // [sx, sy, sw, sh, dx, dy, dw, dh] in 960x544 PSO L-Menu space (exact parity with Vita & Web)
    private static final int[][] SUB_BLITS_ITEMS = {
            {0, 37, 166, 130,  234, 276, 286, 224},
            {166, 37, 90, 154, 532, 260, 155, 265}
    };
    private static final int[][] SUB_BLITS_PALETTE = {
            {0, 37, 121, 134,   12, 156, 200, 222},
            {121, 37, 135, 86, 240, 290, 338, 215},
            {121, 123, 135, 68, 596, 312, 344, 173}
    };
    private static final int[][] SUB_BLITS_TECHS = {
            {0, 37, 85, 114,   236, 282, 162, 217},
            {85, 37, 171, 154, 410, 262, 280, 252}
    };
    private static final int[][] SUB_BLITS_DEFAULT = {
            {0, 37, 256, 154,  238, 262, 444, 267}
    };

    private static int[][] getStartSubmenuBlits(int hudId) {
        if (hudId == 4 || hudId == 5 || hudId == 6) return SUB_BLITS_ITEMS;
        if (hudId == 3) return SUB_BLITS_PALETTE;
        if (hudId == 11) return SUB_BLITS_TECHS;
        return SUB_BLITS_DEFAULT;
    }

    private class GameView extends SurfaceView implements SurfaceHolder.Callback, Runnable {
        private Thread renderThread;
        private Thread audioThread;
        private volatile boolean running = false;
        private volatile boolean audioPaused = false;
        private AudioTrack audioTrack;
        private volatile int resScale = 2;
        private volatile int pendingScale = 2;
        private volatile int activeEng0Scale = 2;
        private volatile int activeBaseW = DS_WIDE_W;
        private volatile int surfaceW = 960;
        private volatile int surfaceH = 544;
        private Bitmap eng0Bmp = Bitmap.createBitmap(DS_WIDE_W * 2, DS_H * 2, Bitmap.Config.ARGB_8888);
        private final Bitmap eng1Bmp = Bitmap.createBitmap(DS_W, DS_H, Bitmap.Config.ARGB_8888);
        private final Bitmap eng1AlphaBmp = Bitmap.createBitmap(DS_W, DS_H, Bitmap.Config.ARGB_8888);

        private final int[] feInts = new int[96];
        private final byte[] feNames = new byte[464];
        private final int[] allSlotInts = new int[75];
        private final byte[] allSlotNames = new byte[240];
        private volatile boolean hasAllSlots = false;
        private volatile boolean hasFe = false;
        private final int[] fmapHdr = new int[10];
        private final byte[] fmapRooms = new byte[36 * 8];
        private volatile boolean hasFieldMap = false;
        private final byte[] shopBytes = new byte[2984];
        private volatile int shopViewMode = 0;
        private final byte[] subBytes = new byte[4564];
        private volatile boolean hasSubmenu = false;
        private final int[] classArtBuf = new int[DS_W * 110];
        private final Bitmap classArtBmp = Bitmap.createBitmap(DS_W, 110, Bitmap.Config.ARGB_8888);
        private volatile boolean hasClassArt = false;
        private Bitmap menuIconsBmp = null;
        private boolean menuIconsTried = false;
        private final Bitmap[] actIconsBmp = new Bitmap[2];
        private final boolean[] actIconsTried = new boolean[2];
        private final Bitmap[] raceArtBmp = new Bitmap[3];
        private final boolean[] raceArtTried = new boolean[3];

        private int readLe32(byte[] b, int off) {
            return (b[off] & 0xff) | ((b[off + 1] & 0xff) << 8)
                    | ((b[off + 2] & 0xff) << 16) | ((b[off + 3] & 0xff) << 24);
        }
        private String readCstr(byte[] b, int off, int maxLen) {
            int n = 0;
            while (n < maxLen && b[off + n] != 0) n++;
            return new String(b, off, n, java.nio.charset.StandardCharsets.US_ASCII);
        }
        private volatile float measuredFps = 60.0f;

        private final Paint bmpPaint = new Paint(Paint.FILTER_BITMAP_FLAG);
        private final Paint crispPaint = new Paint();
        private final Paint uiFill = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint uiStroke = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint uiText = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint pFill = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint pStroke = new Paint(Paint.ANTI_ALIAS_FLAG);
        private final Paint pText = new Paint(Paint.ANTI_ALIAS_FLAG);

        private final Rect topRect = new Rect();
        private final Rect botRect = new Rect();
        private final Rect lobbyLeftRect = new Rect();
        private final Rect lobbyRightRect = new Rect();
        private final Rect dialogRect = new Rect();
        private final Rect tmpSrc = new Rect();
        private final RectF tmpDst = new RectF();
        private final RectF vnSkipBtn = new RectF(748f, 14f, 844f, 46f);
        private final RectF vnLogBtn  = new RectF(854f, 14f, 946f, 46f);
        private final RectF smSettingsBtn = new RectF(240f, 468f, 424f, 502f);

        private final RectF toggleBtn = new RectF();
        private final RectF resBtn = new RectF();
        private final RectF modeBtn = new RectF();
        private final RectF swapBtn = new RectF();
        private final RectF[] vBtns = new RectF[12];
        private final String[] vLabels = {"A", "B", "SEL", "STA", "▶", "◀", "▲", "▼", "R", "L", "X", "Y"};

        GameView(Context ctx) {
            super(ctx);
            getHolder().addCallback(this);
            bmpPaint.setFilterBitmap(true);
            crispPaint.setFilterBitmap(false);
            crispPaint.setAntiAlias(false);
            uiFill.setColor(Color.argb(95, 30, 41, 59));
            uiStroke.setStyle(Paint.Style.STROKE);
            uiStroke.setStrokeWidth(2.5f);
            uiStroke.setColor(Color.argb(170, 56, 189, 248));
            uiText.setColor(Color.argb(220, 226, 232, 240));
            uiText.setTextAlign(Paint.Align.CENTER);
            pStroke.setStyle(Paint.Style.STROKE);
            pText.setTypeface(Typeface.create(Typeface.SANS_SERIF, Typeface.BOLD));
            for (int i = 0; i < vBtns.length; i++) vBtns[i] = new RectF();
        }

        void cycleResScale() {
            pendingScale = (pendingScale % 4) + 1;
        }

        private int computeBaseW(int w, int h) {
            boolean hasHardwareDual = (!singleScreen && secondaryPres != null);
            if (!singleScreen && !hasHardwareDual) {
                // Spanned dual-screen (e.g. Anbernic RG DS Plus 5:3 top + 4:3 bottom, or RG DS 4:3 + 4:3)
                return (aspectMode == 2) ? DS_WIDE_5_3_W : DS_W;
            }
            switch (aspectMode) {
                case 1: return DS_W;             // 4:3 (Nintendo DS / RG DS)
                case 2: return DS_WIDE_5_3_W;    // 5:3 (Anbernic RG DS Plus / 3DS Top)
                case 3: return DS_WIDE_16_10_W;  // 16:10
                case 4: return DS_WIDE_W;        // 16:9 (AYN Thor Top / Phones)
                case 5: return DS_WIDE_21_9_W;   // 21:9 Ultrawide
                default: {
                    if (w > 0 && h > 0) {
                        int bw = Math.round(DS_H * (float) w / (float) h) & ~1;
                        return Math.max(DS_W, Math.min(DS_WIDE_21_9_W, bw));
                    }
                    return DS_WIDE_W;
                }
            }
        }

        private void layoutRects(int w, int h) {
            surfaceW = w;
            surfaceH = h;
            boolean landscape = w > h;
            boolean hasHardwareDual = (!singleScreen && secondaryPres != null);
            int bw = computeBaseW(w, h);
            if (singleScreen || hasHardwareDual) {
                int sw = w;
                int sh = (int) (sw * (DS_H / (float) bw));
                if (sh > h) { sh = h; sw = (int) (sh * (bw / (float) DS_H)); }
                int x0 = (w - sw) / 2;
                int y0 = (h - sh) / 2;
                topRect.set(x0, y0, x0 + sw, y0 + sh);

                int subW = w;
                int subH = (int) (subW * (DS_H / (float) DS_W));
                if (subH > h) { subH = h; subW = (int) (subH * (DS_W / (float) DS_H)); }
                int sx0 = (w - subW) / 2;
                int sy0 = (h - subH) / 2;
                botRect.set(sx0, sy0, sx0 + subW, sy0 + subH);

                // NPC Dialog centered bottom panel
                int dh = (int) (h * 0.54f);
                int dw = (dh * DS_W) / DS_H;
                if (dw > w - 16) { dw = w - 16; dh = (dw * DS_H) / DS_W; }
                int dx0 = (w - dw) / 2;
                int dy0 = h - dh - Math.max(8, h / 60);
                dialogRect.set(dx0, dy0, dx0 + dw, dy0 + dh);
            } else if (landscape) {
                int sw = w / 2;
                int sh = (int) (sw * (DS_H / (float) DS_W));
                if (sh > h) { sh = h; sw = (int) (sh * (DS_W / (float) DS_H)); }
                int y0 = (h - sh) / 2;
                int x0 = (w - sw * 2) / 2;
                topRect.set(x0, y0, x0 + sw, y0 + sh);
                botRect.set(x0 + sw, y0, x0 + sw * 2, y0 + sh);
            } else {
                // Vertical stacked Dual-Screen (supports Anbernic RG DS 4:3+4:3 & RG DS Plus 5:3+4:3 cleanly!)
                int halfH = h / 2;
                int topH = halfH;
                int topW = (int) (topH * (bw / (float) DS_H));
                if (topW > w) { topW = w; topH = (int) (topW * (DS_H / (float) bw)); }
                int tx0 = (w - topW) / 2;
                int ty0 = (halfH - topH) / 2;
                topRect.set(tx0, ty0, tx0 + topW, ty0 + topH);

                int botH = h - halfH;
                int botW = (int) (botH * (DS_W / (float) DS_H));
                if (botW > w) { botW = w; botH = (int) (botW * (DS_H / (float) DS_W)); }
                int bx0 = (w - botW) / 2;
                int by0 = halfH + (h - halfH - botH) / 2;
                botRect.set(bx0, by0, bx0 + botW, by0 + botH);
            }

            // Compact top-center utility pill strip (never overlaps Top-Left HP or Top-Right Radar!)
            float u = Math.min(w, h) * 0.105f;
            float pillH = Math.max(26f, u * 0.40f);
            float pillW = Math.max(54f, u * 0.88f);
            float gap = Math.max(6f, u * 0.12f);
            int numPills = singleScreen ? 4 : 3;
            float totalW = numPills * pillW + (numPills - 1) * gap;
            float px = (w - totalW) * 0.5f;
            float py = Math.max(4f, h * 0.01f);
            resBtn.set(px, py, px + pillW, py + pillH);
            px += pillW + gap;
            modeBtn.set(px, py, px + pillW, py + pillH);
            px += pillW + gap;
            if (singleScreen) {
                swapBtn.set(px, py, px + pillW, py + pillH);
                px += pillW + gap;
            } else {
                swapBtn.set(0, 0, 0, 0);
            }
            toggleBtn.set(px, py, px + pillW, py + pillH);

            float m = u * 0.35f;
            float cxL = m + u * 1.4f;
            float cyL = h - m - u * 1.4f;
            vBtns[6].set(cxL - u * 0.45f, cyL - u * 1.35f, cxL + u * 0.45f, cyL - u * 0.45f);
            vBtns[7].set(cxL - u * 0.45f, cyL + u * 0.45f, cxL + u * 0.45f, cyL + u * 1.35f);
            vBtns[5].set(cxL - u * 1.35f, cyL - u * 0.45f, cxL - u * 0.45f, cyL + u * 0.45f);
            vBtns[4].set(cxL + u * 0.45f, cyL - u * 0.45f, cxL + u * 1.35f, cyL + u * 0.45f);

            float cxR = w - m - u * 1.4f;
            float cyR = h - m - u * 1.4f;
            vBtns[10].set(cxR - u * 0.45f, cyR - u * 1.35f, cxR + u * 0.45f, cyR - u * 0.45f);
            vBtns[1].set(cxR - u * 0.45f, cyR + u * 0.45f, cxR + u * 0.45f, cyR + u * 1.35f);
            vBtns[11].set(cxR - u * 1.35f, cyR - u * 0.45f, cxR - u * 0.45f, cyR + u * 0.45f);
            vBtns[0].set(cxR + u * 0.45f, cyR - u * 0.45f, cxR + u * 1.35f, cyR + u * 0.45f);

            vBtns[9].set(m, m * 0.5f, m + u * 1.1f, m * 0.5f + u * 0.6f);
            vBtns[8].set(w - m - u * 1.1f, m * 0.5f, w - m, m * 0.5f + u * 0.6f);

            float midX = w * 0.5f;
            vBtns[2].set(midX - u * 1.1f, h - m - u * 0.55f, midX - u * 0.1f, h - m);
            vBtns[3].set(midX + u * 0.1f, h - m - u * 0.55f, midX + u * 1.1f, h - m);
            uiText.setTextSize(Math.max(12f, pillH * 0.46f));
        }

        private boolean mapSingleScreenTouch(float x, float y, int[] outXY) {
            int gs = hasFe ? feInts[0] : -1;
            int pg = hasFe ? feInts[1] : -1;
            int hud = hasFe ? feInts[31] : -1;
            if (singleSwapped || (gs == 9 && pg == 2)) {
                if (botRect.contains((int) x, (int) y)) {
                    outXY[0] = (int) (((x - botRect.left) * DS_W) / Math.max(1, botRect.width()));
                    outXY[1] = (int) (((y - botRect.top) * DS_H) / Math.max(1, botRect.height()));
                    return true;
                }
                return false;
            }
            if (gs == 1 && (hud == 14 || hud == 2)) {
                if (dialogRect.contains((int) x, (int) y)) {
                    outXY[0] = (int) (((x - dialogRect.left) * DS_W) / Math.max(1, dialogRect.width()));
                    outXY[1] = (int) (((y - dialogRect.top) * DS_H) / Math.max(1, dialogRect.height()));
                    return true;
                }
                return false;
            }
            if (gs == 1 && hud >= 3 && hud != 4 && hud != 5 && hud != 6 && hud != 7
                    && hud != 11 && hud != 12 && hud != 15 && hud != 16 && hud != 19
                    && topRect.width() > 0 && topRect.height() > 0) {
                float vx = ((x - topRect.left) * VW) / topRect.width();
                float vy = ((y - topRect.top) * VH) / topRect.height();
                for (int[] b : getStartSubmenuBlits(hud)) {
                    if (vx >= b[4] && vx < b[4] + b[6] && vy >= b[5] && vy < b[5] + b[7]) {
                        outXY[0] = Math.max(0, Math.min(255, (int) (b[0] + ((vx - b[4]) * b[2]) / b[6])));
                        outXY[1] = Math.max(0, Math.min(191, (int) (b[1] + ((vy - b[5]) * b[3]) / b[7])));
                        return true;
                    }
                }
                return false;
            }
            if (gs == 8 && topRect.width() > 0 && topRect.height() > 0) {
                // Matches psz_shop_menu_rect_in (Left Panel menu body: x=24..568 / 960, y=56..484 / 544)
                float bx0 = topRect.width() * (24f / 960f);
                float bx1 = topRect.width() * (568f / 960f);
                float by0 = topRect.height() * (56f / 544f);
                float by1 = topRect.height() * (484f / 544f);
                float aw = bx1 - bx0, ah = aw * DS_H / DS_W;
                if (ah > (by1 - by0)) { ah = by1 - by0; aw = ah * DS_W / DS_H; }
                float ax0 = topRect.left + bx0 + ((bx1 - bx0) - aw) * 0.5f;
                float ay0 = topRect.top + by0 + ((by1 - by0) - ah) * 0.5f;
                int tx = (int) (((x - ax0) * DS_W) / Math.max(1f, aw));
                int ty = (int) (((y - ay0) * DS_H) / Math.max(1f, ah));
                if (tx >= 0 && tx < DS_W && ty >= 0 && ty < DS_H) {
                    outXY[0] = tx;
                    outXY[1] = ty;
                    return true;
                }
                return false;
            }
            // Fallback DS overlay screens (e.g. Visual Chat / Wi-Fi setup)
            if (gs != 0 && gs != 1 && gs != 3 && gs != 9 && gs != 10 && gs != 12 && gs != 14
                    && botRect.contains((int) x, (int) y)) {
                outXY[0] = (int) (((x - botRect.left) * DS_W) / Math.max(1, botRect.width()));
                outXY[1] = (int) (((y - botRect.top) * DS_H) / Math.max(1, botRect.height()));
                return true;
            }
            return false;
        }

        @Override
        public boolean onTouchEvent(MotionEvent e) {
            int act = e.getActionMasked();
            int upIdx = (act == MotionEvent.ACTION_POINTER_UP || act == MotionEvent.ACTION_UP)
                    ? e.getActionIndex() : -1;

            if (act == MotionEvent.ACTION_DOWN) {
                float dx = e.getX(), dy = e.getY();
                if (toggleBtn.contains(dx, dy)) {
                    showOverlay = !showOverlay;
                    return true;
                }
                if (resBtn.contains(dx, dy)) {
                    cycleResScale();
                    return true;
                }
                if (modeBtn.contains(dx, dy)) {
                    if (singleScreen) {
                        if (aspectMode + 1 < ASPECT_LABELS.length) {
                            aspectMode++;
                        } else {
                            singleScreen = false;
                            aspectMode = 0;
                        }
                    } else {
                        singleScreen = true;
                        aspectMode = 0;
                    }
                    savePrefs();
                    syncSecondaryDisplay();
                    return true;
                }
                if (singleScreen && swapBtn.contains(dx, dy)) {
                    singleSwapped = !singleSwapped;
                    return true;
                }
                // Single-Screen tap shortcuts: Title tap -> Start; VN Skip/Log pills -> X/Y
                if (singleScreen && !singleSwapped && hasFe && topRect.width() > 0 && topRect.height() > 0) {
                    int gs = feInts[0];
                    float vx = ((dx - topRect.left) * VW) / topRect.width();
                    float vy = ((dy - topRect.top) * VH) / topRect.height();
                    if (gs == 0) {
                        pulseLoMask = (1 << 3); // Start
                        pulseXyMask = 0;
                        pulseFrames = 5;
                        return true;
                    }
                    if (gs == 12) {
                        if (vnSkipBtn.contains(vx, vy)) {
                            pulseLoMask = 0; pulseXyMask = (1 << 10); pulseFrames = 5; // X
                            return true;
                        }
                        if (vnLogBtn.contains(vx, vy)) {
                            pulseLoMask = 0; pulseXyMask = (1 << 11); pulseFrames = 5; // Y
                            return true;
                        }
                    }
                    if ((gs == 10 || inGameOptions) && vx >= 28f && vx <= 452f && vy >= 68f && vy <= 496f) {
                        int row = (int) ((vy - 68f) / 35.5f);
                        if (row >= 0 && row < OPT_ROW_COUNT) {
                            optCursor = row;
                            triggerOptionRow(row, true);
                            return true;
                        }
                    }
                    if ((gs == 10 || inGameOptions) && vy >= 452f && vy <= 490f) {
                        if (vx >= 488f && vx <= 696f) {
                            launchExportSave();
                            return true;
                        }
                        if (vx >= 708f && vx <= 916f) {
                            launchImportSave();
                            return true;
                        }
                    }
                    if (gs == 1 && curHudId == 1 && !inGameOptions && smSettingsBtn.contains(vx, vy)) {
                        inGameOptions = true;
                        optCursor = 0;
                        return true;
                    }
                }
            }

            int lo = 0, xy = 0;
            int tx = 0, ty = 0, td = 0;
            int[] mapped = new int[2];
            if (act != MotionEvent.ACTION_CANCEL) {
                int count = e.getPointerCount();
                for (int p = 0; p < count; p++) {
                    if (p == upIdx) continue;
                    float x = e.getX(p), y = e.getY(p);
                    boolean hitBtn = false;
                    if (showOverlay) {
                        for (int b = 0; b < vBtns.length; b++) {
                            if (vBtns[b].contains(x, y)) {
                                if (b < 10) lo |= (1 << b);
                                else xy |= (1 << b);
                                hitBtn = true;
                                break;
                            }
                        }
                    }
                    if (!hitBtn) {
                        if (singleScreen) {
                            if (mapSingleScreenTouch(x, y, mapped)) {
                                tx = mapped[0]; ty = mapped[1]; td = 1;
                            }
                        } else if (botRect.contains((int) x, (int) y)) {
                            tx = (int) (((x - botRect.left) * DS_W) / Math.max(1, botRect.width()));
                            ty = (int) (((y - botRect.top) * DS_H) / Math.max(1, botRect.height()));
                            td = 1;
                        }
                    }
                }
            }
            vpadLoMask = lo;
            vpadXyMask = xy;
            touchX = tx;
            touchY = ty;
            touchDown = td;
            return true;
        }

        @Override
        public void surfaceCreated(SurfaceHolder holder) {
            running = true;
            renderThread = new Thread(this, "PSZ-Render");
            renderThread.start();
        }

        @Override
        public void surfaceChanged(SurfaceHolder holder, int format, int width, int height) {
            layoutRects(width, height);
        }

        @Override
        public void surfaceDestroyed(SurfaceHolder holder) {
            stopLoop();
        }

        void setAudioPaused(boolean paused) {
            audioPaused = paused;
            AudioTrack at = audioTrack;
            if (at != null) {
                try {
                    if (paused) at.pause();
                    else if (running) at.play();
                } catch (IllegalStateException ignored) {}
            }
        }

        private void startAudioThread() {
            if (audioThread != null) return;
            audioThread = new Thread(() -> {
                Process.setThreadPriority(Process.THREAD_PRIORITY_AUDIO);
                final int rate = 44100;
                final int chunkFrames = 512;
                int minBytes = AudioTrack.getMinBufferSize(
                        rate, AudioFormat.CHANNEL_OUT_STEREO, AudioFormat.ENCODING_PCM_16BIT);
                int bufBytes = Math.max(minBytes, chunkFrames * 4 * 4);
                AudioTrack at = null;
                try {
                    AudioAttributes attrs = new AudioAttributes.Builder()
                            .setUsage(AudioAttributes.USAGE_GAME)
                            .setContentType(AudioAttributes.CONTENT_TYPE_SONIFICATION)
                            .build();
                    AudioFormat fmt = new AudioFormat.Builder()
                            .setSampleRate(rate)
                            .setEncoding(AudioFormat.ENCODING_PCM_16BIT)
                            .setChannelMask(AudioFormat.CHANNEL_OUT_STEREO)
                            .build();
                    at = new AudioTrack(attrs, fmt, bufBytes, AudioTrack.MODE_STREAM, 0);
                    audioTrack = at;
                    if (!audioPaused) at.play();
                    short[] pcm = new short[chunkFrames * 2];
                    while (running) {
                        if (audioPaused) {
                            try { Thread.sleep(15); } catch (InterruptedException ignored) {}
                            continue;
                        }
                        int got = nativeAudioMix(pcm, chunkFrames);
                        if (got > 0) {
                            at.write(pcm, 0, got * 2);
                        }
                    }
                } catch (Throwable ignored) {
                } finally {
                    audioTrack = null;
                    if (at != null) {
                        try { at.pause(); at.flush(); at.release(); } catch (Throwable ignored) {}
                    }
                }
            }, "PSZ-Audio");
            audioThread.setDaemon(true);
            audioThread.start();
        }

        // ---- Single-Screen Vector UI Drawing Helpers (960x544 virtual space) ----
        private void drawRoundBox(Canvas c, float x, float y, float w, float h, float r,
                                  int fillCol, int strokeCol, float strokeW) {
            tmpDst.set(x, y, x + w, y + h);
            if (fillCol != 0) {
                pFill.setColor(fillCol);
                c.drawRoundRect(tmpDst, r, r, pFill);
            }
            if (strokeCol != 0 && strokeW > 0f) {
                pStroke.setColor(strokeCol);
                pStroke.setStrokeWidth(strokeW);
                c.drawRoundRect(tmpDst, r, r, pStroke);
            }
        }

        private void drawTxt(Canvas c, String s, float x, float y, float sz, int col, Paint.Align align) {
            pText.setTextSize(sz);
            pText.setColor(col);
            pText.setTextAlign(align);
            c.drawText(s, x, y, pText);
        }

        private float drawWrappedTxt(Canvas c, String s, float x, float y, float maxW, float sz,
                                     float lineH, int maxLines, int col) {
            if (s == null || s.isEmpty()) return y;
            pText.setTextSize(sz);
            pText.setColor(col);
            pText.setTextAlign(Paint.Align.LEFT);
            int pos = 0, n = s.length(), drawn = 0;
            while (pos < n && drawn < maxLines) {
                while (pos < n && s.charAt(pos) == ' ') pos++;
                if (pos >= n) break;
                int nl = s.indexOf('\n', pos);
                int lim = (nl >= 0) ? nl : n;
                int end = lim;
                while (end > pos && pText.measureText(s, pos, end) > maxW) {
                    int sp = s.lastIndexOf(' ', end - 1);
                    if (sp > pos) end = sp;
                    else end--;
                }
                if (end <= pos) end = Math.min(lim, pos + 1);
                c.drawText(s.substring(pos, end).trim(), x, y, pText);
                y += lineH;
                drawn++;
                pos = end;
                if (pos < n && s.charAt(pos) == '\n') pos++;
            }
            return y;
        }

        private Bitmap ensureMenuIconsBmp() {
            if (!menuIconsTried) {
                menuIconsTried = true;
                int[] px = nativeGetMenuIconsArgb();
                if (px != null && px.length == 432 * 16) {
                    menuIconsBmp = Bitmap.createBitmap(px, 432, 16, Bitmap.Config.ARGB_8888);
                }
            }
            return menuIconsBmp;
        }

        private Bitmap ensureActIconsBmp(int bank) {
            if (bank < 0 || bank > 1) return null;
            if (!actIconsTried[bank]) {
                actIconsTried[bank] = true;
                int[] px = nativeGetActIconsArgb(bank);
                if (px != null && px.length >= 24 * 24 && (px.length % 24) == 0) {
                    actIconsBmp[bank] = Bitmap.createBitmap(px, px.length / 24, 24, Bitmap.Config.ARGB_8888);
                }
            }
            return actIconsBmp[bank];
        }

        private Bitmap ensureRaceArtBmp(int r) {
            if (r < 0 || r > 2) return null;
            if (!raceArtTried[r]) {
                raceArtTried[r] = true;
                int[] px = nativeGetRaceArtArgb(r);
                if (px != null && px.length == 252 * 116) {
                    raceArtBmp[r] = Bitmap.createBitmap(px, 252, 116, Bitmap.Config.ARGB_8888);
                }
            }
            return raceArtBmp[r];
        }

        private void drawMenuIcon(Canvas c, int slot, float dx, float dy, float dw, float dh) {
            Bitmap b = ensureMenuIconsBmp();
            if (b == null || slot < 0 || slot >= 27) return;
            tmpSrc.set(slot * 16, 0, (slot + 1) * 16, 16);
            tmpDst.set(dx, dy, dx + dw, dy + dh);
            c.drawBitmap(b, tmpSrc, tmpDst, crispPaint);
        }

        private void drawActIcon(Canvas c, int bank, int spr, float dx, float dy, float dw, float dh) {
            Bitmap b = ensureActIconsBmp(bank);
            if (b == null || spr < 0 || (spr + 1) * 24 > b.getWidth()) return;
            tmpSrc.set(spr * 24, 0, (spr + 1) * 24, 24);
            tmpDst.set(dx, dy, dx + dw, dy + dh);
            c.drawBitmap(b, tmpSrc, tmpDst, crispPaint);
        }

        private void drawStepper(Canvas c, int activeStep, String step1Label) {
            String[] lbls = {step1Label, "2. CLASS", "3. CUSTOMIZE"};
            float pw = 148f, ph = 24f, sep = 18f;
            float totW = pw * 3f + sep * 2f;
            float sx = (VW - totW) * 0.5f, sy = 14f;
            drawRoundBox(c, sx - 10f, sy - 4f, totW + 20f, ph + 8f, 8f,
                    Color.argb(226, 206, 228, 246), Color.argb(215, 76, 118, 164), 1.4f);
            float cx = sx;
            for (int i = 0; i < 3; i++) {
                boolean act = (i == activeStep);
                boolean done = (i < activeStep);
                int bg = act ? Color.argb(248, 242, 168, 28)
                        : (done ? Color.argb(236, 232, 244, 255) : Color.argb(200, 196, 218, 238));
                int br = act ? Color.rgb(196, 112, 12) : Color.rgb(112, 152, 192);
                int tc = act ? Color.rgb(22, 24, 34) : (done ? Color.rgb(24, 52, 86) : Color.rgb(72, 102, 134));
                drawRoundBox(c, cx, sy, pw, ph, 6f, bg, br, act ? 1.8f : 1.1f);
                drawTxt(c, lbls[i], cx + pw * 0.5f, sy + 16.5f, 11.5f, tc, Paint.Align.CENTER);
                cx += pw;
                if (i < 2) {
                    drawTxt(c, ">", cx + sep * 0.5f, sy + 16.5f, 12f, Color.rgb(48, 76, 112), Paint.Align.CENTER);
                    cx += sep;
                }
            }
        }

        private void drawNativeSubmenu(Canvas c, int hud, String okLbl, String backLbl) {
            // Icy-blue frosted single-screen submenus (HUD 3, 4, 5, 6, 11, 12):
            // Left list panel + bottom-right Detail Card replacing the 1/4 stats panel!
            int tabCnt = Math.max(0, Math.min(4, readLe32(subBytes, 12)));
            int actTab = readLe32(subBytes, 16);
            int bagUsed = readLe32(subBytes, 20);
            int bagCap = readLe32(subBytes, 24);
            int itemCnt = readLe32(subBytes, 28);
            int selIdx = readLe32(subBytes, 32);
            int rowBase = readLe32(subBytes, 36);
            int rowCnt = Math.max(0, Math.min(48, readLe32(subBytes, 40)));
            int detValid = readLe32(subBytes, 44);
            int detRarity = readLe32(subBytes, 48);
            int statCnt = Math.max(0, Math.min(6, readLe32(subBytes, 52)));
            int detClsMask = readLe32(subBytes, 56);
            int detPlyGrp = readLe32(subBytes, 60);
            int popMode = readLe32(subBytes, 64);
            int popCur = readLe32(subBytes, 68);
            int popCnt = Math.max(0, Math.min(4, readLe32(subBytes, 72)));
            int popQty = readLe32(subBytes, 76);
            int popMax = readLe32(subBytes, 80);

            String title = readCstr(subBytes, 88, 32);
            String listTitle = readCstr(subBytes, 120, 32);
            String detName = readCstr(subBytes, 216, 36);
            String detSub = readCstr(subBytes, 252, 36);
            String detDesc = readCstr(subBytes, 288, 144);
            if (title.isEmpty()) title = hudSubLabel(hud);

            // Top-left status card + top-right angled header badge
            drawPsoStatusCard(c, 10f, 10f, 208f, 82f);
            drawRoundBox(c, VW - 252f, 12f, 240f, 34f, 8f,
                    Color.argb(242, 38, 70, 118), Color.argb(235, 198, 226, 252), 1.8f);
            drawTxt(c, title.toUpperCase(Locale.US), VW - 132f, 34.5f, 16f, Color.WHITE, Paint.Align.CENTER);

            if (hud == 12) {
                // Save screen: centered icy-blue confirmation/progress card
                String sm1 = readCstr(subBytes, 736, 64);
                String sm2 = readCstr(subBytes, 800, 64);
                String sm3 = readCstr(subBytes, 864, 64);
                String pMsg = readCstr(subBytes, 464, 160);
                float sx = 240f, sy = 122f, sw = 480f, sh = 304f;
                drawGlassWindow(c, sx, sy, sw, sh, "SAVE GAME");
                drawRoundBox(c, sx + 14f, sy + 48f, sw - 28f, 92f, 8f,
                        Color.argb(240, 244, 250, 255), Color.rgb(138, 174, 208), 1.3f);
                drawTxt(c, sm1.isEmpty() ? "Character Data" : sm1, sx + 26f, sy + 74f, 14.5f, Color.rgb(20, 38, 68), Paint.Align.LEFT);
                if (!sm2.isEmpty()) drawTxt(c, sm2, sx + 26f, sy + 98f, 12.5f, Color.rgb(52, 84, 122), Paint.Align.LEFT);
                if (!sm3.isEmpty()) drawTxt(c, sm3, sx + 26f, sy + 120f, 12.5f, Color.rgb(66, 98, 136), Paint.Align.LEFT);
                drawWrappedTxt(c, pMsg.isEmpty() ? "Would you like to save your game?" : pMsg,
                        sx + 20f, sy + 162f, sw - 40f, 13.5f, 18f, 2, Color.rgb(20, 38, 68));
                if (popMode == 3) {
                    int nBtn = Math.max(2, Math.min(2, popCnt));
                    for (int pi = 0; pi < nBtn; pi++) {
                        String plbl = readCstr(subBytes, 624 + pi * 24, 24);
                        if (plbl.isEmpty()) plbl = (pi == 0) ? "Yes" : "No";
                        drawGlassPill(c, sx + 14f, sy + 194f + pi * 48f, sw - 28f, 42f, popCur == pi, plbl, "", "");
                    }
                }
                drawHintBar(c, okLbl + ": CONFIRM   ·   " + backLbl + ": BACK");
                return;
            }

            if (hud == 3) {
                // Action Palette (HUD[3]): 6-slot equipped Set 1/Set 2 bar + 4-col scrolling Action List grid + bottom-right detail card
                int palInList = readLe32(subBytes, 928);
                int palSlotCur = readLe32(subBytes, 932);
                int palListCur = readLe32(subBytes, 936);
                int palListScroll = readLe32(subBytes, 940);
                int palListCnt = Math.max(0, Math.min(32, readLe32(subBytes, 944)));
                int detBank = subBytes[948 + 2] & 0xff;
                int detSpr = subBytes[948 + 3] & 0xff;

                float lx = 12f, ly = 100f, lw = 382f, lh = 398f;
                drawGlassWindow(c, lx, ly, lw, lh, listTitle.isEmpty() ? "ACTION PALETTE" : listTitle);

                // 6-slot bar (Set 1 & Set 2)
                float py = ly + 46f;
                drawTxt(c, "SET 1", lx + 14f, py + 11f, 10.5f, Color.rgb(34, 68, 114), Paint.Align.LEFT);
                drawTxt(c, "SET 2 (HOLD R)", lx + 14f + 186f, py + 11f, 10.5f, Color.rgb(168, 92, 14), Paint.Align.LEFT);
                py += 16f;
                for (int si = 0; si < 6; si++) {
                    int sb = subBytes[956 + si * 8 + 2] & 0xff;
                    int ss = subBytes[956 + si * 8 + 3] & 0xff;
                    float sx = lx + 12f + (si % 3) * 58f + (si >= 3 ? 186f : 0f);
                    boolean isSel = (si == palSlotCur);
                    int bg = isSel ? Color.argb(248, 244, 174, 34) : Color.argb(232, 238, 248, 255);
                    int br = isSel ? Color.rgb(196, 110, 10) : Color.rgb(122, 160, 198);
                    drawRoundBox(c, sx, py, 52f, 44f, 6f, bg, br, isSel ? 2.2f : 1.2f);
                    if (sb <= 1) drawActIcon(c, sb, ss, sx + 14f, py + 10f, 24f, 24f);
                }
                py += 56f;

                // 4-column Action List icon grid
                drawTxt(c, "ACTION LIST (" + (palListCur + 1) + "/" + Math.max(1, palListCnt) + ")",
                        lx + 14f, py + 10f, 11f, Color.rgb(34, 68, 114), Paint.Align.LEFT);
                py += 18f;
                float cw = 84f, ch = 58f, cgx = 6f, cgy = 8f;
                int startIdx = Math.max(0, palListScroll) * 4;
                for (int gi = 0; gi < 16; gi++) {
                    int idx = startIdx + gi;
                    int col = gi & 3, row = gi >> 2;
                    float gx = lx + 14f + col * (cw + cgx);
                    float gy = py + row * (ch + cgy);
                    if (gy + ch > ly + lh - 8f) break;
                    boolean isSel = (palInList != 0 && idx == palListCur);
                    int bg = isSel ? Color.argb(248, 244, 174, 34) : Color.argb(idx < palListCnt ? 232 : 120, 238, 248, 255);
                    int br = isSel ? Color.rgb(196, 110, 10) : Color.rgb(138, 172, 206);
                    drawRoundBox(c, gx, gy, cw, ch, 7f, bg, br, isSel ? 2.2f : 1.1f);
                    if (idx < palListCnt) {
                        int cb = subBytes[1004 + idx * 8 + 2] & 0xff;
                        int cs = subBytes[1004 + idx * 8 + 3] & 0xff;
                        if (cb <= 1) drawActIcon(c, cb, cs, gx + (cw - 32f) * 0.5f, gy + (ch - 32f) * 0.5f, 32f, 32f);
                    }
                }

                // Bottom-Right Detail Card (replaces 1/4 stats panel)
                float dx = 562f, dy = 266f, dw = 386f, dh = 232f;
                drawGlassWindow(c, dx, dy, dw, dh, "ACTION DETAIL");
                drawRoundBox(c, dx + 12f, dy + 48f, dw - 24f, dh - 60f, 8f,
                        Color.argb(242, 246, 251, 255), Color.rgb(142, 174, 206), 1.2f);
                if (detBank <= 1) drawActIcon(c, detBank, detSpr, dx + 22f, dy + 58f, 28f, 28f);
                drawTxt(c, detName.isEmpty() ? "---" : detName, dx + (detBank <= 1 ? 58f : 22f), dy + 74f, 14.5f, Color.rgb(18, 34, 62), Paint.Align.LEFT);
                if (!detSub.isEmpty()) drawTxt(c, detSub, dx + (detBank <= 1 ? 58f : 22f), dy + 90f, 11.5f, Color.rgb(66, 94, 126), Paint.Align.LEFT);
                drawWrappedTxt(c, detDesc, dx + 22f, dy + 118f, dw - 44f, 12.5f, 18f, 5, Color.rgb(34, 54, 82));
                drawHintBar(c, palInList != 0
                        ? ("D-PAD: ACTION (" + palListCnt + ")   ·   " + okLbl + ": ASSIGN   ·   " + backLbl + ": CANCEL")
                        : ("◀▶: SELECT SLOT   ·   " + okLbl + ": CHANGE ACTION   ·   " + backLbl + ": BACK"));
                return;
            }

            // Standard Native Submenu List (Items HUD[4], Equip HUD[5], Mags HUD[6], Techs HUD[11])
            float lx = 12f, ly = 100f, lw = 342f, lh = 398f;
            String hdr = listTitle.isEmpty() ? title : listTitle;
            drawGlassWindow(c, lx, ly, lw, lh, hdr);
            if (bagCap > 0) {
                String bStr = bagUsed + " / " + bagCap;
                drawTxt(c, bStr, lx + lw - 18f, ly + 29.5f, 13f, Color.rgb(218, 238, 255), Paint.Align.RIGHT);
            }
            float cy = ly + 46f;
            if (tabCnt > 1) {
                float tw = (lw - 20f - (tabCnt - 1) * 4f) / tabCnt;
                for (int t = 0; t < tabCnt; t++) {
                    float tx = lx + 10f + t * (tw + 4f);
                    boolean act = (t == actTab);
                    drawRoundBox(c, tx, cy, tw, 24f, 6f,
                            act ? Color.argb(248, 244, 174, 34) : Color.argb(226, 236, 246, 255),
                            act ? Color.rgb(196, 110, 10) : Color.rgb(138, 172, 206), act ? 1.8f : 1.1f);
                    drawTxt(c, readCstr(subBytes, 152 + t * 16, 16), tx + tw * 0.5f, cy + 16.5f, 11.5f,
                            Color.rgb(20, 32, 54), Paint.Align.CENTER);
                }
                cy += 30f;
            }

            float rowH = 34f, gap = 4f;
            int vis = Math.max(4, (int) ((ly + lh - 12f - cy) / (rowH + gap)));
            int relSel = selIdx - rowBase;
            int winStart = (rowCnt > vis) ? Math.max(0, Math.min(rowCnt - vis, relSel - vis / 2)) : 0;
            if (rowCnt == 0) {
                drawTxt(c, "(Empty)", lx + lw * 0.5f, cy + 40f, 13.5f, Color.rgb(66, 94, 128), Paint.Align.CENTER);
            } else {
                for (int r = 0; r < vis && (winStart + r) < rowCnt; r++) {
                    int ro = 1876 + (winStart + r) * 56;
                    String rname = readCstr(subBytes, ro, 32);
                    String rtag = readCstr(subBytes, ro + 32, 16);
                    boolean isEq = subBytes[ro + 49] != 0;
                    boolean isDim = subBytes[ro + 50] != 0;
                    int ibank = subBytes[ro + 52] & 0xff;
                    int ispr = subBytes[ro + 53] & 0xff;
                    int badge = subBytes[ro + 54] & 0xff;
                    boolean isSel = (rowBase + winStart + r) == selIdx;
                    float ry = cy + r * (rowH + gap);

                    drawRoundBox(c, lx + 10f, ry, lw - 20f, rowH, 7f,
                            isSel ? Color.argb(248, 244, 172, 30) : Color.argb(isDim ? 172 : 232, 242, 248, 255),
                            isSel ? Color.rgb(196, 110, 10) : Color.rgb(138, 172, 206), isSel ? 2f : 1.1f);

                    float tx = lx + 16f;
                    // Status badge ([E] = slot 13, [Ø] = slot 14)
                    if (badge == 1 || isEq) {
                        drawMenuIcon(c, 13, tx, ry + 9f, 16f, 16f);
                        tx += 18f;
                    } else if (badge == 2) {
                        drawMenuIcon(c, 14, tx, ry + 9f, 16f, 16f);
                        tx += 18f;
                    }
                    // Row icon: Techniques (hud 11) -> actIconsBmp bank 0/1; Items/Equip/Mags -> menuIconsBmp (bank 0->0..8, bank 1->9..12)
                    if (hud == 11) {
                        if (ibank <= 1) {
                            drawActIcon(c, ibank, ispr, tx, ry + 6f, 22f, 22f);
                            tx += 26f;
                        }
                    } else {
                        int mSlot = (ibank == 0 && ispr < 9) ? ispr : ((ibank == 1 && ispr < 4) ? (9 + ispr) : -1);
                        if (mSlot >= 0) {
                            drawMenuIcon(c, mSlot, tx, ry + 8f, 18f, 18f);
                            tx += 22f;
                        }
                    }
                    int tcol = isSel ? Color.rgb(22, 24, 34) : (isDim ? Color.argb(145, 36, 52, 76) : Color.rgb(20, 34, 58));
                    drawTxt(c, rname, tx, ry + 22f, 13f, tcol, Paint.Align.LEFT);
                    if (!rtag.isEmpty()) {
                        drawTxt(c, rtag, lx + lw - 18f, ry + 22f, 12f,
                                isSel ? Color.rgb(66, 36, 4) : Color.rgb(52, 84, 122), Paint.Align.RIGHT);
                    }
                }
            }

            // Bottom-Right Detail Card (replaces the 1/4 stats panel in ALL submenus!)
            float dx = 548f, dy = 240f, dw = 400f, dh = 258f;
            if (hud == 11) {
                int tLv = readLe32(subBytes, 1264);
                int ppNorm = readLe32(subBytes, 1268);
                int ppChg = readLe32(subBytes, 1272);
                int nBank = subBytes[1276 + 2] & 0xff, nSpr = subBytes[1276 + 3] & 0xff;
                int cBank = subBytes[1284 + 2] & 0xff, cSpr = subBytes[1284 + 3] & 0xff;
                String nName = readCstr(subBytes, 1292, 32);
                String cName = readCstr(subBytes, 1324, 32);
                String nDesc = readCstr(subBytes, 1356, 128);
                String cDesc = readCstr(subBytes, 1484, 128);
                drawGlassWindow(c, dx, dy, dw, dh, (detName.isEmpty() ? "TECHNIQUE" : detName) + (tLv > 0 ? ("  LV " + tLv) : ""));
                drawRoundBox(c, dx + 10f, dy + 46f, dw - 20f, 94f, 7f,
                        Color.argb(242, 246, 251, 255), Color.rgb(142, 174, 206), 1.2f);
                if (nBank <= 1) drawActIcon(c, nBank, nSpr, dx + 18f, dy + 54f, 24f, 24f);
                drawTxt(c, nName.isEmpty() ? "Normal" : nName, dx + 48f, dy + 70f, 13f, Color.rgb(20, 36, 66), Paint.Align.LEFT);
                drawTxt(c, "PP " + ppNorm, dx + dw - 18f, dy + 70f, 12f, Color.rgb(28, 102, 186), Paint.Align.RIGHT);
                drawWrappedTxt(c, nDesc, dx + 18f, dy + 94f, dw - 36f, 11.5f, 15.5f, 3, Color.rgb(42, 66, 98));

                drawRoundBox(c, dx + 10f, dy + 148f, dw - 20f, 98f, 7f,
                        Color.argb(242, 252, 248, 236), Color.rgb(204, 154, 72), 1.2f);
                if (cBank <= 1) drawActIcon(c, cBank, cSpr, dx + 18f, dy + 156f, 24f, 24f);
                drawTxt(c, cName.isEmpty() ? "Charged" : cName, dx + 48f, dy + 172f, 13f, Color.rgb(122, 64, 8), Paint.Align.LEFT);
                drawTxt(c, "PP " + ppChg, dx + dw - 18f, dy + 172f, 12f, Color.rgb(176, 88, 10), Paint.Align.RIGHT);
                drawWrappedTxt(c, cDesc, dx + 18f, dy + 196f, dw - 36f, 11.5f, 15.5f, 3, Color.rgb(74, 58, 36));
            } else if (detValid != 0 && !detName.isEmpty()) {
                drawGlassWindow(c, dx, dy, dw, dh, detName);
                // Rarity stars (right side of header)
                if (detRarity > 0) {
                    int nStars = Math.min(7, detRarity);
                    float sx0 = dx + dw - 16f - nStars * 13f;
                    for (int si = 0; si < nStars; si++) {
                        int starSlot = (detRarity >= 6) ? 17 : 15; // Red 6-7* or Gold
                        drawMenuIcon(c, starSlot, sx0 + si * 13f, dy + 16f, 14f, 14f);
                    }
                }
                drawRoundBox(c, dx + 10f, dy + 46f, dw - 20f, dh - 56f, 7f,
                        Color.argb(242, 246, 251, 255), Color.rgb(142, 174, 206), 1.2f);
                float iy = dy + 64f;
                if (!detSub.isEmpty()) {
                    drawTxt(c, detSub, dx + 18f, iy, 12f, Color.rgb(66, 94, 128), Paint.Align.LEFT);
                    // Class compatibility badges (HH..NF)
                    if (detClsMask != 0) {
                        float bx = dx + dw - 18f - 7 * 17f;
                        for (int ci = 0; ci < 7; ci++) {
                            boolean allow = ((detClsMask & (1 << ci)) != 0);
                            drawMenuIcon(c, allow ? (19 + ci) : 18, bx + ci * 17f, iy - 13f, 16f, 16f);
                            if (ci == detPlyGrp) {
                                drawMenuIcon(c, 26, bx + ci * 17f, iy - 13f, 16f, 16f);
                            }
                        }
                    }
                    iy += 18f;
                }
                if (!detDesc.isEmpty()) {
                    iy = drawWrappedTxt(c, detDesc, dx + 18f, iy, dw - 36f, 11.8f, 15.5f, 3, Color.rgb(34, 56, 86));
                    iy += 4f;
                }
                if (statCnt > 0) {
                    pFill.setColor(Color.argb(180, 150, 178, 206));
                    c.drawRect(dx + 18f, iy - 6f, dx + dw - 18f, iy - 5f, pFill);
                    iy += 10f;
                    for (int s = 0; s < statCnt; s++) {
                        int so = 1612 + s * 44;
                        String sk = readCstr(subBytes, so, 16);
                        String sv = readCstr(subBytes, so + 16, 24);
                        int sd = readLe32(subBytes, so + 40);
                        drawTxt(c, sk, dx + 18f, iy, 12f, Color.rgb(60, 88, 120), Paint.Align.LEFT);
                        int vc = sd > 0 ? Color.rgb(20, 132, 62) : (sd < 0 ? Color.rgb(204, 38, 38) : Color.rgb(20, 34, 58));
                        drawTxt(c, sv, dx + dw - 18f, iy, 12f, vc, Paint.Align.RIGHT);
                        iy += 17.5f;
                    }
                }
            }

            // Submenu Action List (popup_mode == 1) or Drop Quantity (popup_mode == 2)
            if (popMode == 1 || popMode == 2) {
                String pTitle = readCstr(subBytes, 432, 32);
                String pMsg = readCstr(subBytes, 464, 160);
                float pw = 340f;
                float ph = (popMode == 2) ? 168f : Math.max(150f, 76f + popCnt * 42f + (pMsg.isEmpty() ? 0f : 42f));
                float px = (VW - pw) * 0.5f, py = (VH - ph) * 0.5f;
                drawGlassWindow(c, px, py, pw, ph, pTitle.isEmpty() ? "ACTION" : pTitle);
                float my = py + 52f;
                if (!pMsg.isEmpty()) {
                    my = drawWrappedTxt(c, pMsg, px + 18f, my + 12f, pw - 36f, 12.5f, 17f, 3, Color.rgb(22, 42, 74));
                    my += 6f;
                }
                if (popMode == 2) {
                    drawRoundBox(c, px + 24f, my + 6f, pw - 48f, 44f, 8f,
                            Color.argb(244, 244, 176, 36), Color.rgb(196, 110, 10), 2f);
                    drawTxt(c, "◀   " + popQty + " / " + popMax + "   ▶", px + pw * 0.5f, my + 34f, 17f, Color.rgb(22, 24, 34), Paint.Align.CENTER);
                } else {
                    for (int pi = 0; pi < popCnt; pi++) {
                        String plbl = readCstr(subBytes, 624 + pi * 24, 24);
                        boolean pen = readLe32(subBytes, 720 + pi * 4) != 0;
                        boolean psel = (pi == popCur);
                        drawGlassPill(c, px + 14f, my + pi * 40f, pw - 28f, 34f, psel, plbl, pen ? "" : "—", "");
                    }
                }
            }

            String hBar = (tabCnt > 1)
                    ? ("↑↓: SELECT (" + itemCnt + ")   ·   " + okLbl + ": ACTION   ·   " + backLbl + ": BACK   ·   L/R: TABS")
                    : ("↑↓: SELECT   ·   " + okLbl + ": SELECT   ·   " + backLbl + ": BACK   ·   START: CLOSE");
            drawHintBar(c, hBar);
        }

        private void drawHintBar(Canvas c, String text) {
            drawRoundBox(c, 22f, VH - 34f, VW - 44f, 26f, 8f,
                    Color.argb(196, 12, 24, 46), Color.argb(150, 96, 165, 224), 1.4f);
            drawTxt(c, text, VW * 0.5f, VH - 16f, 13.5f, Color.rgb(218, 236, 255), Paint.Align.CENTER);
        }

        private void drawGlassWindow(Canvas c, float x, float y, float w, float h, String ribbon) {
            // Frosted-white PSZ glass window matching psz-godot / Web / Vita
            drawRoundBox(c, x, y, w, h, 10f,
                    Color.argb(232, 236, 246, 255), Color.argb(225, 76, 124, 174), 2.2f);
            // Ribbon header
            drawRoundBox(c, x + 8f, y + 8f, w - 16f, 32f, 6f,
                    Color.argb(245, 24, 62, 114), Color.argb(210, 96, 172, 238), 1.5f);
            drawTxt(c, ribbon, x + 20f, y + 29.5f, 15.5f, Color.WHITE, Paint.Align.LEFT);
        }

        private void drawGlassPill(Canvas c, float x, float y, float w, float h, boolean sel,
                                   String title, String tag, String sub) {
            int bg = sel ? Color.argb(245, 238, 146, 20) : Color.argb(228, 212, 230, 246);
            int br = sel ? Color.argb(255, 162, 76, 8)   : Color.argb(210, 124, 162, 198);
            int tc = sel ? Color.WHITE : Color.rgb(18, 36, 66);
            int sc = sel ? Color.rgb(255, 242, 208) : Color.rgb(58, 92, 132);
            drawRoundBox(c, x, y, w, h, 7f, bg, br, sel ? 2.2f : 1.3f);
            // Left accent pip
            drawRoundBox(c, x + 8f, y + h * 0.28f, 5f, h * 0.44f, 2f,
                    sel ? Color.WHITE : Color.rgb(42, 106, 176), 0, 0f);
            float ty = (sub != null && !sub.isEmpty()) ? (y + h * 0.46f) : (y + h * 0.62f);
            drawTxt(c, title, x + 20f, ty, 15.5f, tc, Paint.Align.LEFT);
            if (sub != null && !sub.isEmpty()) {
                drawTxt(c, sub, x + 20f, y + h * 0.82f, 11.5f, sc, Paint.Align.LEFT);
            }
            if (tag != null && !tag.isEmpty()) {
                drawTxt(c, tag, x + w - 12f, ty, 13.5f, sel ? Color.WHITE : Color.rgb(36, 78, 132), Paint.Align.RIGHT);
            }
        }

        private void drawPsoStatusCard(Canvas c, float x, float y, float w, float h) {
            int as = feInts[5];
            String pname = (as >= 0 && as < 3) ? readCstr(feNames, 16 + as * 16, 16) : "";
            if (pname.isEmpty()) pname = "HUNTER";
            int lv = feInts[32];
            int hp = Math.max(0, feInts[33]);
            int mhp = Math.max(1, feInts[34]);
            int pp = Math.max(0, feInts[35]);
            int mpp = Math.max(1, feInts[36]);
            float hpPct = Math.min(1f, hp / (float) mhp);
            float ppPct = Math.min(1f, pp / (float) mpp);

            drawRoundBox(c, x, y, w, h, 8f,
                    Color.argb(232, 12, 26, 52), Color.argb(210, 74, 160, 224), 1.8f);
            // Gem + Name + Lv
            drawRoundBox(c, x + 10f, y + 12f, 10f, 10f, 3f, Color.rgb(56, 210, 255), Color.WHITE, 1f);
            drawTxt(c, pname, x + 26f, y + 22f, 14.5f, Color.WHITE, Paint.Align.LEFT);
            drawTxt(c, "Lv" + lv, x + w - 10f, y + 22f, 14f, Color.rgb(120, 224, 255), Paint.Align.RIGHT);

            // HP bar
            drawTxt(c, "HP", x + 10f, y + 48f, 11.5f, Color.rgb(168, 212, 246), Paint.Align.LEFT);
            drawRoundBox(c, x + 32f, y + 38f, w - 98f, 12f, 4f, Color.rgb(22, 38, 66), 0, 0f);
            drawRoundBox(c, x + 32f, y + 38f, (w - 98f) * hpPct, 12f, 4f,
                    hpPct <= 0.25f ? Color.rgb(245, 72, 72) : Color.rgb(56, 224, 116), 0, 0f);
            drawTxt(c, hp + "/" + mhp, x + w - 8f, y + 48f, 11.5f, Color.WHITE, Paint.Align.RIGHT);

            // PP bar
            drawTxt(c, "PP", x + 10f, y + 72f, 11.5f, Color.rgb(168, 212, 246), Paint.Align.LEFT);
            drawRoundBox(c, x + 32f, y + 62f, w - 98f, 12f, 4f, Color.rgb(22, 38, 66), 0, 0f);
            drawRoundBox(c, x + 32f, y + 62f, (w - 98f) * ppPct, 12f, 4f, Color.rgb(66, 178, 255), 0, 0f);
            drawTxt(c, pp + "/" + mpp, x + w - 8f, y + 72f, 11.5f, Color.WHITE, Paint.Align.RIGHT);
        }

        private void drawPsoInfoPanel(Canvas c, float x, float y, float w, float h, String pcls) {
            drawRoundBox(c, x, y, w, h, 8f,
                    Color.argb(232, 12, 26, 52), Color.argb(210, 74, 160, 224), 1.8f);
            drawRoundBox(c, x + 8f, y + 8f, w - 16f, 24f, 5f,
                    Color.argb(220, 24, 58, 108), Color.argb(180, 96, 178, 242), 1.2f);
            drawTxt(c, "◀   L  " + (psoInfoPage + 1) + " / 4  R   ▶",
                    x + w * 0.5f, y + 24.5f, 12.5f, Color.rgb(190, 232, 255), Paint.Align.CENTER);

            String[][] rows;
            if (psoInfoPage == 0) {
                rows = new String[][]{
                        {"Lv", String.valueOf(feInts[32])},
                        {"Type", pcls},
                        {"Exp Pts", String.format(Locale.US, "%,d", feInts[39])},
                        {"To Next Lv", String.format(Locale.US, "%,d", feInts[40])},
                        {"Meseta", String.format(Locale.US, "%,d", feInts[38])}
                };
            } else if (psoInfoPage == 1) {
                rows = new String[][]{
                        {"ATP", String.valueOf(feInts[41])},
                        {"ATA", String.valueOf(feInts[45])},
                        {"HP", feInts[33] + " / " + feInts[34]},
                        {"PP", feInts[35] + " / " + feInts[36]},
                        {"PB Charge", Math.max(0, Math.min(100, feInts[37])) + "%"}
                };
            } else if (psoInfoPage == 2) {
                rows = new String[][]{
                        {"DFP", String.valueOf(feInts[42])},
                        {"EVP", String.valueOf(feInts[44])},
                        {"MST", String.valueOf(feInts[43])},
                        {"Class", pcls},
                        {"Status", feInts[33] > 0 ? "Normal" : "KO"}
                };
            } else {
                String p1 = actionLabel(feInts[47]) + "/" + actionLabel(feInts[48]) + "/" + actionLabel(feInts[49]);
                String p2 = actionLabel(feInts[50]) + "/" + actionLabel(feInts[51]) + "/" + actionLabel(feInts[52]);
                rows = new String[][]{
                        {"Palette P1", p1},
                        {"Palette P2", p2},
                        {"Meseta", String.format(Locale.US, "%,d", feInts[38])},
                        {"PB Gauge", Math.max(0, Math.min(100, feInts[37])) + "%"},
                        {"Active Pg", "Page " + (feInts[46] == 1 ? "2" : "1")}
                };
            }
            float ry = y + 54f;
            float step = (h - 46f) / rows.length;
            for (String[] r : rows) {
                drawTxt(c, r[0], x + 12f, ry, 12.5f, Color.rgb(152, 198, 236), Paint.Align.LEFT);
                drawTxt(c, r[1], x + w - 12f, ry, 12.5f, Color.WHITE, Paint.Align.RIGHT);
                ry += step;
            }
        }

        private void drawPsoLFrame(Canvas c) {
            // PSO L-Shaped dark-navy frame: left column (0..226) + bottom dock (252..544), live 3D open top-right!
            pFill.setColor(Color.argb(214, 8, 18, 36));
            c.drawRect(0f, 0f, 226f, VH, pFill);
            c.drawRect(226f, 252f, VW, VH, pFill);
            pStroke.setColor(Color.argb(190, 74, 156, 222));
            pStroke.setStrokeWidth(2f);
            c.drawLine(226f, 0f, 226f, 252f, pStroke);
            c.drawLine(226f, 252f, VW, 252f, pStroke);
        }

        private void drawSingleScreen(Canvas c, boolean swapLcd) {
            int gs = hasFe ? feInts[0] : -1;
            int pg = hasFe ? feInts[1] : -1;
            int hud = hasFe ? feInts[31] : -1;
            int pStyle = resolvePromptStyle();
            String southLbl = (pStyle == 2) ? "×" : (pStyle == 3 ? "B" : (pStyle == 4 ? "S" : "A"));
            String eastLbl  = (pStyle == 2) ? "○" : (pStyle == 3 ? "A" : (pStyle == 4 ? "E" : "B"));
            String westLbl  = (pStyle == 2) ? "□" : (pStyle == 3 ? "Y" : (pStyle == 4 ? "W" : "X"));
            String northLbl = (pStyle == 2) ? "△" : (pStyle == 3 ? "X" : (pStyle == 4 ? "N" : "Y"));
            String okLbl = confirmSouth ? southLbl : eastLbl;
            String backLbl = confirmSouth ? eastLbl : southLbl;

            if (singleSwapped) {
                c.drawBitmap(swapLcd ? eng1Bmp : eng0Bmp, null, botRect, crispPaint);
                return;
            }

            // Multi-Play Lobby (GS 4/5/6): True Single-Screen glass panel over full-bleed 3D Party Showcase!
            if (gs == 4 || gs == 5 || gs == 6) {
                c.drawBitmap(eng0Bmp, null, topRect, resScale <= 1 ? crispPaint : bmpPaint);
                c.save();
                c.translate(topRect.left, topRect.top);
                c.scale(topRect.width() / VW, topRect.height() / VH);
                int lstate = feInts[1];
                int cur = feInts[2];
                int peers = Math.max(1, feInts[3]);
                int rcnt = Math.max(0, Math.min(4, feInts[4]));
                int lmode = feInts[32];
                int rstat = feInts[37];
                drawGlassWindow(c, 26f, 36f, 468f, 412f, gs == 4 ? "MULTI-PLAY LOBBY" : "ONLINE / WIRELESS");
                float cy = 88f;
                if (gs != 4) {
                    drawGlassPill(c, 38f, cy, 444f, 58f, true, "MULTI-PLAY RELAY", "", "Use Multi-Play to host or join live parties.");
                } else if (lstate == 0) {
                    drawGlassPill(c, 38f, cy,       444f, 60f, cur == 0, "Form Party", "HOST",   "Open a new Multi-Play room (up to 4 players)");
                    drawGlassPill(c, 38f, cy + 70f, 444f, 60f, cur != 0, "Join Party", "SEARCH", "Search for open rooms on the relay server");
                } else if (lstate == 1) {
                    drawGlassPill(c, 38f, cy, 444f, 60f, peers < 2, "Room Open — " + peers + " / 4 Players", "HOST",
                            peers >= 2 ? "Party ready! Confirm to lock entry." : "Waiting for other Hunters to join...");
                    if (peers >= 2) {
                        drawGlassPill(c, 38f, cy + 70f, 444f, 56f, true, "Lock Party & Prepare", "READY", "Confirm to close entry and depart");
                    }
                } else if (lstate == 2) {
                    if (rcnt <= 0) {
                        drawGlassPill(c, 38f, cy, 444f, 60f, true, "Scanning for Open Parties...", "SCAN", "Open rooms appear here automatically.");
                    } else {
                        for (int i = 0; i < rcnt; i++) {
                            String rn = (i < 3) ? readCstr(feNames, 160 + i * 16, 16) : readCstr(feNames, 64, 32);
                            if (rn.isEmpty()) rn = "Open Party " + (i + 1);
                            drawGlassPill(c, 38f, cy + i * 56f, 444f, 50f, cur == i, (i + 1) + ". " + rn, "JOIN", "");
                        }
                    }
                } else if (lstate == 3) {
                    drawGlassPill(c, 38f, cy, 444f, 60f, true, "Joined Party — " + peers + " / 4 Players", "GUEST",
                            "Waiting for the Party Leader to lock entry...");
                } else if (lstate == 4) {
                    drawGlassPill(c, 38f, cy, 444f, 60f, lmode != 0 || rstat == 2,
                            "Party Locked — " + peers + " / 4 Hunters", rstat == 2 ? "GO!" : "LOCKED",
                            rstat == 2 ? "Departing to Dairon City..."
                                    : (lmode == 0 ? "Confirm to depart to Dairon City!" : "Waiting for leader to depart..."));
                    if (lmode == 0 && rstat != 2 && peers >= 2) {
                        drawGlassPill(c, 38f, cy + 70f, 444f, 56f, true, "Depart to Dairon City", "GO!", "");
                    }
                } else {
                    drawGlassPill(c, 38f, cy, 444f, 60f, true, "Connection Lost", "RETURN", "Press Confirm to return to lobby menu.");
                }
                drawHintBar(c, okLbl + ": SELECT   ·   " + backLbl + ": BACK   ·   SWAP: PICTOCHAT / DS VIEW");
                c.restore();
                return;
            }

            // Base full-bleed Engine 0 HD canvas (crisp nearest-neighbor at 1x, GS 8 Shops, and GS 12 VN text, #86)
            boolean useCrisp = (resScale <= 1 || gs == 8 || gs == 12);
            c.drawBitmap(eng0Bmp, null, topRect, useCrisp ? crispPaint : bmpPaint);

            // GS 9 Page 2 (Character Name Keyboard): centered touchable DS keyboard + hint bar
            if (gs == 9 && pg == 2) {
                c.drawBitmap(eng1Bmp, null, botRect, crispPaint);
                c.save();
                c.translate(topRect.left, topRect.top);
                c.scale(topRect.width() / VW, topRect.height() / VH);
                drawHintBar(c, okLbl + ": TYPE   ·   " + backLbl + ": BACKSPACE   ·   L: CHARSET   ·   START: FINISH");
                c.restore();
                return;
            }

            // GS 1 Online Assembly Gate Panel (HUD 14) or Visual Chat / Pictochat (HUD 2): centered touchable DS canvas
            if (gs == 1 && (hud == 14 || hud == 2)) {
                c.drawBitmap(eng1Bmp, null, dialogRect, crispPaint);
                pStroke.setColor(Color.argb(200, 92, 174, 238));
                pStroke.setStrokeWidth(2f);
                c.drawRect(dialogRect, pStroke);
                return;
            }
            // GS 1 Native Single-Screen Message Pack / Quest Notice Dialog (HUD 15 / 16, #83)
            if (gs == 1 && (hud == 15 || hud == 16)) {
                c.save();
                c.translate(topRect.left, topRect.top);
                c.scale(topRect.width() / VW, topRect.height() / VH);
                String title = (hud == 16) ? "QUEST NOTICE" : "MESSAGE PACK";
                String body = readCstr(feNames, 208, 256);
                if (body.isEmpty()) body = "Reading data...";
                drawGlassWindow(c, 170f, VH - 254f, 620f, 208f, title);
                drawRoundBox(c, 186f, VH - 202f, 588f, 118f, 8f,
                        Color.argb(242, 240, 246, 254), Color.argb(220, 120, 158, 200), 1.4f);
                String[] rawLines = body.split("\n");
                float ly = VH - 178f;
                for (String rl : rawLines) {
                    int pos = 0;
                    while (pos < rl.length() && ly <= VH - 94f) {
                        int end = Math.min(rl.length(), pos + 52);
                        if (end < rl.length()) {
                            int sp = rl.lastIndexOf(' ', end);
                            if (sp > pos) end = sp;
                        }
                        drawTxt(c, rl.substring(pos, end).trim(), 202f, ly, 14f, Color.rgb(20, 34, 58), Paint.Align.LEFT);
                        ly += 21f;
                        pos = (end < rl.length() && rl.charAt(end) == ' ') ? end + 1 : end;
                    }
                }
                drawHintBar(c, okLbl + " / " + backLbl + ": CLOSE");
                c.restore();
                return;
            }

            // Enter 960x544 normalized virtual Single-Screen UI space
            c.save();
            c.translate(topRect.left, topRect.top);
            c.scale(topRect.width() / VW, topRect.height() / VH);

            if (gs == 0) {
                // Title Screen: vector emblem + blinking PRESS START
                boolean blink = ((feInts[15] >> 5) & 1) == 0;
                drawTxt(c, "PHANTASY STAR", VW * 0.5f + 2f, 126f, 44f, Color.argb(160, 12, 34, 72), Paint.Align.CENTER);
                drawTxt(c, "PHANTASY STAR", VW * 0.5f, 124f, 44f, Color.WHITE, Paint.Align.CENTER);
                drawRoundBox(c, VW * 0.5f - 170f, 138f, 340f, 3.5f, 2f, Color.rgb(245, 192, 56), 0, 0f);
                drawRoundBox(c, VW * 0.5f - 96f, 157f, 22f, 22f, 11f, Color.rgb(66, 212, 255), Color.WHITE, 2f);
                drawTxt(c, "ZERO", VW * 0.5f + 16f, 180f, 34f, Color.rgb(218, 244, 255), Paint.Align.CENTER);
                int pillA = blink ? 235 : 115;
                drawRoundBox(c, VW * 0.5f - 135f, VH - 94f, 270f, 40f, 20f,
                        Color.argb(pillA, 14, 34, 68), Color.argb(pillA, 96, 198, 255), 2f);
                drawTxt(c, "PRESS START", VW * 0.5f, VH - 68f, 19f, Color.argb(pillA, 255, 255, 255), Paint.Align.CENTER);
                drawTxt(c, "PHANTASY STAR ZERO  ·  ANDROID SINGLE-SCREEN",
                        VW * 0.5f, VH - 28f, 11.5f, Color.argb(180, 188, 216, 246), Paint.Align.CENTER);
            } else if (gs == 3) {
                if (pg == 0) {
                    // Scrollable 15-Slot Select File (7 visible rows + vertical scrollbar + 2 side-by-side footer buttons)
                    int spg = (feInts[95] >= 0 && feInts[95] < 5) ? feInts[95] : 0;
                    int cur = feInts[2];
                    int absSlot = (cur >= 0 && cur < 3) ? (spg * 3 + cur) : (spg * 3);
                    drawGlassWindow(c, 24f, 26f, 404f, 472f, "SELECT FILE");

                    int visSlots = 7;
                    int winStart = Math.max(0, Math.min(15 - visSlots, absSlot - 3));
                    float listX = 36f, listY = 74f, listW = 368f, rowH = 44f, gap = 5f;
                    for (int vi = 0; vi < visSlots; vi++) {
                        int si = winStart + vi;
                        boolean occ;
                        int cid, lv;
                        String sname;
                        if (hasAllSlots) {
                            int b = si * 5;
                            occ = allSlotInts[b] != 0;
                            cid = allSlotInts[b + 1];
                            lv = Math.max(1, allSlotInts[b + 2]);
                            sname = readCstr(allSlotNames, si * 16, 16);
                        } else {
                            int local = si - spg * 3;
                            if (local >= 0 && local < 3) {
                                int b = 16 + local * 5;
                                occ = feInts[b] != 0;
                                cid = feInts[b + 1];
                                lv = Math.max(1, feInts[b + 2]);
                                sname = readCstr(feNames, 16 + local * 16, 16);
                            } else {
                                occ = false; cid = 0; lv = 1; sname = "";
                            }
                        }
                        if (sname.isEmpty()) sname = "HUNTER";
                        String cn = (cid >= 0 && cid < CLASS_NAMES.length) ? CLASS_NAMES[cid] : "Hunter";
                        String cr = (cid >= 0 && cid < CLASS_RACE.length) ? CLASS_RACE[cid] : "Human";
                        boolean isSel = (cur >= 0 && cur < 3 && si == absSlot);
                        float ry = listY + vi * (rowH + gap);
                        if (occ) {
                            drawGlassPill(c, listX, ry, listW, rowH, isSel,
                                    (si + 1) + ". " + sname, "LV " + lv, cn + " (" + cr + ")");
                        } else {
                            drawGlassPill(c, listX, ry, listW, rowH, isSel,
                                    (si + 1) + ". NEW CHARACTER", "", "Empty Slot " + (si + 1) + " of 15");
                        }
                    }
                    // Vertical scrollbar track + thumb
                    float sbX = listX + listW + 6f, sbY = listY, sbH = visSlots * (rowH + gap) - gap;
                    drawRoundBox(c, sbX, sbY, 6f, sbH, 3f, Color.argb(140, 148, 178, 210), 0, 0f);
                    float thumbH = sbH * (visSlots / 15f);
                    float thumbY = sbY + (sbH - thumbH) * (winStart / (float) (15 - visSlots));
                    drawRoundBox(c, sbX, thumbY, 6f, thumbH, 3f, Color.rgb(46, 128, 208), 0, 0f);

                    // 2 Side-by-Side Footer Buttons (Options / Return to Title)
                    float fy = listY + sbH + 14f;
                    float fw = (listW + 12f - 8f) * 0.5f;
                    drawGlassPill(c, listX, fy, fw, 44f, cur == 3, "OPTIONS", "", "");
                    drawGlassPill(c, listX + fw + 8f, fy, fw, 44f, cur == 4, "TITLE SCREEN", "", "");
                    drawHintBar(c, "↑↓: SCROLL SLOTS (1-15)   ·   " + okLbl + ": SELECT   ·   " + backLbl + ": TITLE   ·   L/R: JUMP PAGE");
                } else if (pg == 2) {
                    int as = (feInts[5] >= 0 && feInts[5] < 3) ? feInts[5] : 0;
                    int b = 16 + as * 5;
                    int cid = feInts[b + 1];
                    int lv = Math.max(1, feInts[b + 2]);
                    int mst = feInts[b + 4];
                    String sname = readCstr(feNames, 16 + as * 16, 16);
                    if (sname.isEmpty()) sname = "HUNTER";
                    String cn = (cid >= 0 && cid < CLASS_NAMES.length) ? CLASS_NAMES[cid] : "Hunter";
                    String cr = (cid >= 0 && cid < CLASS_RACE.length) ? CLASS_RACE[cid] : "Human";
                    drawGlassWindow(c, 28f, 36f, 392f, 456f, "SELECT MODE");
                    drawRoundBox(c, 40f, 84f, 368f, 54f, 7f,
                            Color.argb(230, 206, 228, 248), Color.argb(200, 118, 160, 204), 1.4f);
                    drawTxt(c, sname + "   LV " + lv, 52f, 108f, 16f, Color.rgb(16, 36, 68), Paint.Align.LEFT);
                    drawTxt(c, cn + " (" + cr + ")  ·  " + String.format(Locale.US, "%,d", mst) + " Meseta",
                            52f, 128f, 12.5f, Color.rgb(52, 88, 132), Paint.Align.LEFT);
                    String[][] modes = {
                            {"STORY MODE", "Single Play · Story & Guild Quests"},
                            {"MULTI-PLAY", "Online / Wireless Co-op Lobby"},
                            {"PLAY ALONE / WFC", "Solo Free Field Mode"},
                            {"DRESSING ROOM", "Edit Character Appearance & Voice"},
                            {"DELETE CHARACTER", "Erase This Character Save File"}
                    };
                    int cur = feInts[2];
                    for (int i = 0; i < modes.length; i++) {
                        drawGlassPill(c, 40f, 148f + i * 64f, 368f, 56f, cur == i, modes[i][0], "", modes[i][1]);
                    }
                    drawHintBar(c, okLbl + ": CONFIRM   ·   " + backLbl + ": CHANGE FILE   ·   L / R: ROTATE");
                } else if (pg == 1) {
                    drawGlassWindow(c, 260f, 150f, 440f, 232f, "DELETE CHARACTER?");
                    drawTxt(c, "Erase this character save file permanently?",
                            480f, 222f, 15f, Color.rgb(22, 42, 74), Paint.Align.CENTER);
                    int cur = feInts[2];
                    drawGlassPill(c, 280f, 246f, 400f, 52f, cur == 0, "YES — DELETE", "", "");
                    drawGlassPill(c, 280f, 310f, 400f, 52f, cur != 0, "NO — CANCEL", "", "");
                    drawHintBar(c, okLbl + ": CONFIRM   ·   " + backLbl + ": CANCEL");
                }
            } else if (gs == 9) {
                if (pg == 0) {
                    int sub = feInts[3];
                    int cur = feInts[2];
                    if (sub == 0) {
                        // Panoramic Race Select: Stepper + 3 Horizontal Tabs + Huge ROM Race Art + Verbatim DS Description
                        int rSel = Math.max(0, Math.min(2, cur));
                        drawStepper(c, 0, "1. RACE");
                        float wx = 34f, wy = 50f, ww = 892f, wh = 448f;
                        drawGlassWindow(c, wx, wy, ww, wh, "SELECT RACE");
                        // Horizontal 3-race selector pills
                        float tabW = (ww - 44f) / 3f;
                        for (int r = 0; r < 3; r++) {
                            float tx = wx + 14f + r * (tabW + 8f);
                            drawGlassPill(c, tx, wy + 48f, tabW, 42f, r == rSel,
                                    RACE_NAMES[r].toUpperCase(Locale.US), RACE_CLASSES[r].length + " CLASSES", "");
                        }
                        // Panoramic Race Artwork Showcase
                        float ax = wx + 14f, ay = wy + 100f, aw = ww - 28f, ah = 266f;
                        drawRoundBox(c, ax, ay, aw, ah, 8f,
                                Color.argb(240, 236, 245, 255), Color.rgb(122, 162, 202), 1.4f);
                        Bitmap rArt = ensureRaceArtBmp(rSel);
                        if (rArt != null) {
                            float fitW = aw - 16f, fitH = fitW * (116f / 252f);
                            if (fitH > ah - 12f) { fitH = ah - 12f; fitW = fitH * (252f / 116f); }
                            float ix = ax + (aw - fitW) * 0.5f, iy = ay + (ah - fitH) * 0.5f;
                            tmpDst.set(ix, iy, ix + fitW, iy + fitH);
                            c.drawBitmap(rArt, null, tmpDst, bmpPaint);
                        }
                        // Verbatim DS Race Description Card
                        drawRoundBox(c, ax, ay + ah + 8f, aw, 64f, 8f,
                                Color.argb(242, 246, 251, 255), Color.rgb(138, 174, 208), 1.2f);
                        drawTxt(c, RACE_NAMES[rSel].toUpperCase(Locale.US), ax + 16f, ay + ah + 31f, 15f, Color.rgb(18, 42, 78), Paint.Align.LEFT);
                        drawWrappedTxt(c, RACE_DESC[rSel], ax + 16f, ay + ah + 52f, aw - 32f, 13f, 17f, 2, Color.rgb(34, 62, 98));
                        drawHintBar(c, "◀▶ / ↑↓: SWITCH RACE   ·   " + okLbl + ": NEXT (SELECT CLASS)   ·   " + backLbl + ": FILE SELECT");
                    } else {
                        // Static Non-Expanding Class Select: Stepper + Static Left List + Right Class Art & Verbatim DS Desc
                        int rIdx = Math.max(0, Math.min(2, sub - 1));
                        int[] clist = RACE_CLASSES[rIdx];
                        int selIdx = Math.max(0, Math.min(clist.length - 1, cur));
                        int selCid = clist[selIdx];
                        drawStepper(c, 1, "1. RACE: " + RACE_NAMES[rIdx].toUpperCase(Locale.US));

                        drawGlassWindow(c, 26f, 50f, 272f, 448f, "CHOOSE CLASS");
                        for (int i = 0; i < clist.length; i++) {
                            int cid = clist[i];
                            drawGlassPill(c, 38f, 98f + i * 58f, 248f, 50f, cur == i,
                                    CLASS_NAMES[cid], "", CLASS_ARCH[cid]);
                        }

                        // Right Class Artwork & Verbatim Description Panel
                        float rx = 312f, ry = 50f, rw = 622f, rh = 448f;
                        drawGlassWindow(c, rx, ry, rw, rh, CLASS_NAMES[selCid] + "  ·  " + CLASS_ARCH[selCid]);
                        float ax = rx + 14f, ay = ry + 48f, aw = rw - 28f, ah = 292f;
                        drawRoundBox(c, ax, ay, aw, ah, 8f,
                                Color.argb(242, 238, 246, 255), Color.rgb(122, 162, 202), 1.4f);
                        if (hasClassArt) {
                            float fitW = aw - 16f, fitH = fitW * (110f / 256f);
                            if (fitH > ah - 12f) { fitH = ah - 12f; fitW = fitH * (256f / 110f); }
                            float ix = ax + (aw - fitW) * 0.5f, iy = ay + (ah - fitH) * 0.5f;
                            tmpDst.set(ix, iy, ix + fitW, iy + fitH);
                            c.drawBitmap(classArtBmp, null, tmpDst, bmpPaint);
                        }
                        drawRoundBox(c, ax, ay + ah + 10f, aw, 86f, 8f,
                                Color.argb(244, 246, 251, 255), Color.rgb(138, 174, 208), 1.2f);
                        drawTxt(c, CLASS_NAMES[selCid], ax + 16f, ay + ah + 34f, 16f, Color.rgb(18, 42, 78), Paint.Align.LEFT);
                        drawWrappedTxt(c, CLASS_DESC[selCid], ax + 16f, ay + ah + 58f, aw - 32f, 13.5f, 18f, 2, Color.rgb(34, 62, 98));
                        drawHintBar(c, "↑↓: SELECT CLASS   ·   " + okLbl + ": NEXT (CUSTOMIZE)   ·   " + backLbl + ": RACE SELECT");
                    }
                } else if (pg == 1) {
                    int cid = feInts[8];
                    int cur = feInts[2];
                    boolean dress = feInts[6] != 0;
                    String cn = (cid >= 0 && cid < CLASS_NAMES.length) ? CLASS_NAMES[cid] : "Hunter";
                    drawGlassWindow(c, 28f, 36f, 392f, 460f, (dress ? "DRESSING ROOM · " : "CUSTOMIZE · ") + cn);
                    boolean isCast = (cid >= 10 && cid <= 13);
                    int[] vals = {feInts[9], feInts[10], feInts[12], feInts[11], feInts[13], feInts[14]};
                    int[] maxv = {4, 3, 5, 3, 8, 5};
                    String[] labels = isCast
                            ? new String[]{"Head Parts", "Body Color A", "Body Color B", "Body Color C", "Voice Type", "Mag Color", "Next: Enter Name >"}
                            : new String[]{"Hair Style", "Hair Color", "Costume Color", "Skin Tone", "Voice Type", "Mag Color", "Next: Enter Name >"};
                    int nrows = dress ? 6 : 7;
                    for (int i = 0; i < nrows; i++) {
                        boolean isSave = (i == 5 && dress);
                        boolean isAction = (i == 6 || isSave);
                        String lbl = isSave ? "Save Changes >" : labels[i];
                        String tag = "";
                        if (!isAction) {
                            if (i == 4 && vals[i] >= 8) {
                                tag = "◀ None ▶";
                            } else {
                                int v = Math.max(0, Math.min(maxv[i] - 1, vals[i]));
                                tag = "◀ " + (v + 1) + " / " + maxv[i] + " ▶";
                            }
                        }
                        drawGlassPill(c, 40f, 84f + i * 56f, 368f, 49f, cur == i, lbl, tag, "");
                    }
                    drawHintBar(c, "◀▶: CHANGE   ·   " + okLbl + ": NEXT   ·   Y: VOICE   ·   L/R: ROTATE   ·   " + backLbl + ": BACK");
                } else if (pg == 3) {
                    int cid = feInts[8];
                    int cur = feInts[2];
                    String cn = (cid >= 0 && cid < CLASS_NAMES.length) ? CLASS_NAMES[cid] : "Hunter";
                    String cr = (cid >= 0 && cid < CLASS_RACE.length) ? CLASS_RACE[cid] : "Human";
                    String ca = (cid >= 0 && cid < CLASS_ARCH.length) ? CLASS_ARCH[cid] : "Hunter";
                    String cname = readCstr(feNames, 0, 16);
                    if (cname.isEmpty()) cname = "HUNTER";
                    drawGlassWindow(c, 28f, 64f, 392f, 390f, "CONFIRM CHARACTER");
                    drawRoundBox(c, 40f, 114f, 368f, 134f, 8f,
                            Color.argb(232, 208, 228, 246), Color.argb(190, 122, 162, 202), 1.4f);
                    drawTxt(c, cname, 56f, 148f, 21f, Color.rgb(14, 34, 68), Paint.Align.LEFT);
                    drawTxt(c, cn + " (" + cr + " " + ca + ")", 56f, 178f, 14.5f, Color.rgb(36, 78, 132), Paint.Align.LEFT);
                    String vStr = (feInts[13] >= 8) ? "None" : ((Math.max(0, feInts[13]) + 1) + "/8");
                    int mVal = Math.max(0, Math.min(4, feInts[14]));
                    String vmLine = (feInts[6] != 0) ? ("Voice " + vStr) : ("Voice " + vStr + "  ·  Mag Color " + (mVal + 1) + "/5");
                    drawTxt(c, vmLine,
                            56f, 204f, 13f, Color.rgb(66, 98, 138), Paint.Align.LEFT);
                    drawTxt(c, "Create this character and save?", 56f, 232f, 13.5f, Color.rgb(184, 96, 12), Paint.Align.LEFT);
                    drawGlassPill(c, 40f, 266f, 368f, 56f, cur == 0, "YES — BEGIN ADVENTURE", "", "");
                    drawGlassPill(c, 40f, 334f, 368f, 56f, cur != 0, "NO — EDIT NAME", "", "");
                    drawHintBar(c, okLbl + ": CONFIRM   ·   " + backLbl + ": BACK");
                }
            } else if (gs == 10 || inGameOptions) {
                drawGlassWindow(c, 28f, 20f, 424f, 482f, inGameOptions ? "PORT SETTINGS · CAMERA & CONTROLS" : "OPTIONS · ANDROID");
                String[][] rows = {
                        {"3D Resolution", resScale > 1 ? (resScale + "x HD") : "1x DS", "Shops always render >=2x crisp"},
                        {"Frame Rate", fpsMode + " FPS", "60 FPS interpolated or 30 FPS native"},
                        {"Graphics API", gpuBackendLabel(gpuBackend), "Active: " + gpuActiveTag(activeGpuBackend)},
                        {"Button Prompts", ctrlStyleLabel(controllerStyle), "Positional (N/S/E/W) for generic pads"},
                        {"Confirm & Interact", confirmSouth ? ("Western (" + southLbl + ")") : ("Japanese (" + eastLbl + ")"), "Syncs OK, Talk & Pick Up"},
                        {"Live Menu Walk", liveMenuWalk ? "ON (PSO/PSU)" : "OFF (Classic)", "Analog walk + D-Pad menus"},
                        {"Camera Auto-Follow", camAutoFollow ? "ON (Classic)" : "OFF (Free)", "Decouple camera from movement"},
                        {"Right-Stick Camera", camRstickSens + "% Speed", "Right-stick horizontal orbit speed"},
                        {"Skip Intro Logos", skipIntro ? "ON" : "OFF", "Boot straight to Title Screen"},
                        {"FPS Counter", showFps ? "SHOW" : "HIDE", "Display live FPS overlay"},
                        {"Touch Controls", showOverlay ? "SHOW" : "AUTO/HIDE", "Toggle on-screen virtual gamepad"},
                        {inGameOptions ? "Close Settings" : "Return to Select File", inGameOptions ? "RESUME" : "BACK", "Save preferences and continue"}
                };
                for (int i = 0; i < rows.length; i++) {
                    drawGlassPill(c, 40f, 68f + i * 35.5f, 400f, 32.5f, optCursor == i, rows[i][0], rows[i][1], "");
                }
                // Right-side Live Controller Alignment Diamond Card
                drawGlassWindow(c, 472f, 28f, 460f, 468f, "CONTROLLER ALIGNMENT CHECK");
                float dcx = 702f, dcy = 236f, drad = 82f;
                String[] dLbls = { westLbl, southLbl, eastLbl, northLbl };
                String[] dRoles = {
                        "LEFT: PALETTE 1",
                        confirmSouth ? "BOTTOM: PAL 2 + OK" : "BOTTOM: PAL 2 + BACK",
                        confirmSouth ? "RIGHT: PAL 3 + BACK" : "RIGHT: PAL 3 + OK",
                        "TOP: MENU / INFO"
                };
                float[] dxs = { dcx - drad * 1.45f, dcx, dcx + drad * 1.45f, dcx };
                float[] dys = { dcy, dcy + drad, dcy, dcy - drad };
                boolean[] dHeld = { physWestDown, physSouthDown, physEastDown, physNorthDown };
                for (int di = 0; di < 4; di++) {
                    boolean held = dHeld[di];
                    boolean seen = ((padCheckSeenMask & (1 << di)) != 0);
                    int fill = held ? Color.rgb(234, 179, 8) : (seen ? Color.rgb(22, 128, 68) : Color.rgb(22, 40, 72));
                    int ring = held ? Color.rgb(254, 240, 138) : (seen ? Color.rgb(74, 222, 128) : Color.rgb(96, 178, 248));
                    drawRoundBox(c, dxs[di] - 28f, dys[di] - 28f, 56f, 56f, 28f, fill, ring, 2.4f);
                    drawTxt(c, dLbls[di], dxs[di], dys[di] + 7f, 20f, Color.WHITE, Paint.Align.CENTER);
                    float lyLbl = (di == 3) ? (dys[di] - 38f) : (dys[di] + 46f);
                    drawTxt(c, dRoles[di], dxs[di], lyLbl, 12f,
                            held ? Color.rgb(184, 96, 12) : (seen ? Color.rgb(18, 124, 62) : Color.rgb(36, 70, 118)),
                            Paint.Align.CENTER);
                }
                drawTxt(c, "COMBAT PALETTE: " + westLbl + " (1) · " + southLbl + " (2) · " + eastLbl + " (3)",
                        dcx, 408f, 12.5f, Color.rgb(24, 58, 108), Paint.Align.CENTER);
                drawTxt(c, "MENUS: " + okLbl + " CONFIRM  ·  " + backLbl + " CANCEL",
                        dcx, 430f, 12.5f, Color.rgb(24, 58, 108), Paint.Align.CENTER);
                drawRoundBox(c, 488f, 452f, 208f, 34f, 8f, Color.rgb(22, 62, 118), Color.rgb(96, 184, 248), 1.5f);
                drawTxt(c, "EXPORT SAVE (.SAV)", 592f, 474f, 12f, Color.WHITE, Paint.Align.CENTER);
                drawRoundBox(c, 708f, 452f, 208f, 34f, 8f, Color.rgb(22, 62, 118), Color.rgb(96, 184, 248), 1.5f);
                drawTxt(c, "IMPORT SAVE (.SAV)", 812f, 474f, 12f, Color.WHITE, Paint.Align.CENTER);
                drawHintBar(c, "↑↓: SELECT   ·   ◀▶ / " + okLbl + ": TOGGLE   ·   " + backLbl + ": RETURN");
            } else if (gs == 8 || (gs == 1 && shopViewMode > 0)) {
                if (shopViewMode == 3) {
                    // Native transition frame: keep 3D backdrop clean, ZERO DS flash!
                } else if (shopViewMode > 0) {
                    // Native psz-godot ShopColumns Glass UI (far-left LIST + middle DETAIL + unobstructed Shopkeeper right!)
                    int curType = readLe32(shopBytes, 12);
                    int meseta = readLe32(shopBytes, 16);
                    int pDrops = readLe32(shopBytes, 20);
                    int bagUsed = readLe32(shopBytes, 24);
                    int bagCap = readLe32(shopBytes, 28);
                    int rootCnt = Math.max(0, Math.min(4, readLe32(shopBytes, 32)));
                    int rootCur = readLe32(shopBytes, 36);
                    int tabCnt = Math.max(0, Math.min(4, readLe32(shopBytes, 40)));
                    int actTab = readLe32(shopBytes, 44);
                    int itemCnt = readLe32(shopBytes, 48);
                    int selIdx = readLe32(shopBytes, 52);
                    int rowBase = readLe32(shopBytes, 60);
                    int rowCnt = Math.max(0, Math.min(48, readLe32(shopBytes, 64)));
                    int selPrice = readLe32(shopBytes, 72);
                    int selCanAct = readLe32(shopBytes, 88);
                    int statCnt = Math.max(0, Math.min(6, readLe32(shopBytes, 92)));
                    int dlgAct = readLe32(shopBytes, 96);
                    int dlgCur = readLe32(shopBytes, 100);
                    String title = readCstr(shopBytes, 104, 32);
                    String actLbl = readCstr(shopBytes, 136, 20);
                    if (actLbl.isEmpty()) actLbl = "Select";
                    boolean isPd = (curType == 1);
                    String walVal = isPd ? (String.format(Locale.US, "%,d PD", pDrops))
                            : (String.format(Locale.US, "%,d M", Math.max(0, meseta)));

                    float lx = 18f, ly = 24f, lw = 302f;
                    float lh = (shopViewMode == 1) ? 286f : 496f;
                    float hdrH = 34f, hintH = 28f;
                    drawRoundBox(c, lx, ly, lw, lh, 6f, Color.argb(214, 168, 204, 232), Color.rgb(122, 160, 192), 1.4f);
                    pFill.setColor(Color.rgb(42, 52, 72));
                    c.drawRect(lx, ly, lx + lw, ly + hdrH, pFill);
                    pFill.setColor(Color.rgb(30, 40, 56));
                    c.drawRect(lx + lw * 0.74f, ly, lx + lw, ly + hdrH, pFill);
                    drawTxt(c, title.isEmpty() ? "SHOP" : title, lx + 10f, ly + 23f, 14.5f, Color.WHITE, Paint.Align.LEFT);
                    if (bagCap > 0) {
                        String bStr = "BAG " + bagUsed + "/" + bagCap;
                        pText.setTextSize(10.5f);
                        float bw = pText.measureText(bStr) + 12f;
                        drawRoundBox(c, lx + lw - bw - 8f, ly + 7f, bw, 20f, 8f, Color.argb(228, 22, 38, 62), Color.rgb(118, 156, 190), 1f);
                        drawTxt(c, bStr, lx + lw - bw * 0.5f - 8f, ly + 21f, 10.5f, Color.rgb(218, 236, 252), Paint.Align.CENTER);
                    }

                    float cy = ly + hdrH + 8f;
                    float footY = ly + lh - hintH - 26f;
                    if (shopViewMode == 1) {
                        for (int i = 0; i < rootCnt; i++) {
                            String rlbl = readCstr(shopBytes, 156 + i * 24, 24);
                            boolean isSel = (i == rootCur);
                            drawRoundBox(c, lx + 8f, cy, lw - 16f, 30f, 12f,
                                    isSel ? Color.argb(246, 244, 178, 44) : Color.argb(222, 255, 255, 255),
                                    isSel ? Color.rgb(208, 128, 16) : Color.rgb(138, 168, 200), isSel ? 2f : 1f);
                            drawTxt(c, rlbl, lx + 18f, cy + 20f, 13f, Color.rgb(26, 26, 42), Paint.Align.LEFT);
                            cy += 36f;
                        }
                    } else {
                        if (tabCnt > 1) {
                            float tw = (lw - 16f - (tabCnt - 1) * 4f) / tabCnt;
                            for (int t = 0; t < tabCnt; t++) {
                                float tx = lx + 8f + t * (tw + 4f);
                                boolean act = (t == actTab);
                                drawRoundBox(c, tx, cy, tw, 22f, 9f,
                                        act ? Color.argb(246, 244, 180, 44) : Color.argb(196, 255, 255, 255),
                                        act ? Color.rgb(208, 128, 16) : Color.rgb(138, 168, 200), 1.2f);
                                drawTxt(c, readCstr(shopBytes, 252 + t * 16, 16), tx + tw * 0.5f, cy + 15f, 10.5f,
                                        Color.rgb(26, 26, 42), Paint.Align.CENTER);
                            }
                            cy += 28f;
                        }
                        float rowH = 26f, gap = 4f;
                        int vis = Math.max(3, (int) ((footY - cy - 6f) / (rowH + gap)));
                        int relSel = selIdx - rowBase;
                        int winStart = 0;
                        if (rowCnt > vis) {
                            winStart = Math.max(0, Math.min(rowCnt - vis, relSel - vis / 2));
                        }
                        for (int r = 0; r < vis && (winStart + r) < rowCnt; r++) {
                            int o = 872 + (winStart + r) * 44;
                            String iname = readCstr(shopBytes, o, 32);
                            int iprice = readLe32(shopBytes, o + 32);
                            int iqty = readLe32(shopBytes, o + 36);
                            boolean ieq = shopBytes[o + 42] != 0;
                            boolean iaff = shopBytes[o + 43] != 0;
                            boolean isSel = (rowBase + winStart + r) == selIdx;
                            float py = cy + r * (rowH + gap);
                            drawRoundBox(c, lx + 8f, py, lw - 16f, rowH, 11f,
                                    isSel ? Color.argb(246, 244, 178, 44) : Color.argb(iaff ? 222 : 148, 255, 255, 255),
                                    isSel ? Color.rgb(208, 128, 16) : Color.rgb(138, 168, 200), isSel ? 2f : 1f);
                            String ltxt = ieq ? ("[E] " + iname) : iname;
                            String rtxt = iprice > 0 ? (isPd ? (iprice + " PD") : (String.format(Locale.US, "%,d M", iprice)))
                                    : (iqty > 0 ? ("x" + iqty) : "");
                            int ta = iaff ? 255 : 145;
                            drawTxt(c, ltxt, lx + 16f, py + 17.5f, 12f, Color.argb(ta, 26, 26, 42), Paint.Align.LEFT);
                            if (!rtxt.isEmpty()) {
                                int rc = isSel ? Color.rgb(61, 36, 0) : (isPd ? Color.rgb(119, 51, 187) : Color.rgb(136, 102, 0));
                                drawTxt(c, rtxt, lx + lw - 16f, py + 17.5f, 11.5f, rc, Paint.Align.RIGHT);
                            }
                        }
                    }

                    // Wallet & Hint bar
                    pFill.setColor(Color.argb(210, 108, 146, 180));
                    c.drawRect(lx + 8f, footY, lx + lw - 8f, footY + 1.2f, pFill);
                    drawTxt(c, isPd ? "Photon Drops:" : "Your Meseta:", lx + 10f, footY + 18f, 12f, Color.rgb(42, 52, 72), Paint.Align.LEFT);
                    drawTxt(c, walVal, lx + lw - 10f, footY + 18f, 12f, isPd ? Color.rgb(119, 51, 187) : Color.rgb(122, 88, 0), Paint.Align.RIGHT);
                    float hy = ly + lh - hintH;
                    pFill.setColor(Color.argb(198, 255, 255, 255));
                    c.drawRect(lx + 1f, hy, lx + lw - 1f, ly + lh - 1f, pFill);
                    String shHint = (shopViewMode == 2 && tabCnt > 1)
                            ? (okLbl + ": " + actLbl + "  ·  " + backLbl + ": Back  ·  L/R: Tabs")
                            : (okLbl + ": " + actLbl + "   ·   " + backLbl + ": Back");
                    drawTxt(c, shHint, lx + lw * 0.5f, hy + 19f, 10.5f, Color.rgb(26, 36, 56), Paint.Align.CENTER);

                    // Middle DETAIL Panel (view_mode == 2)
                    if (shopViewMode == 2 && itemCnt > 0) {
                        String sName = readCstr(shopBytes, 316, 36);
                        String sSub = readCstr(shopBytes, 352, 32);
                        String sDesc = readCstr(shopBytes, 384, 112);
                        if (!sName.isEmpty()) {
                            float dx = lx + lw + 12f, dw = 256f, dh = 376f;
                            drawRoundBox(c, dx, ly, dw, dh, 6f, Color.argb(214, 168, 204, 232), Color.rgb(122, 160, 192), 1.4f);
                            pFill.setColor(Color.rgb(42, 52, 72));
                            c.drawRect(dx, ly, dx + dw, ly + hdrH, pFill);
                            pFill.setColor(Color.rgb(30, 40, 56));
                            c.drawRect(dx + dw * 0.74f, ly, dx + dw, ly + hdrH, pFill);
                            drawTxt(c, "DETAIL", dx + 10f, ly + 23f, 14.5f, Color.WHITE, Paint.Align.LEFT);

                            drawRoundBox(c, dx + 8f, ly + hdrH + 8f, dw - 16f, dh - hdrH - 50f, 8f,
                                    Color.argb(236, 255, 255, 255), Color.rgb(150, 178, 204), 1.2f);
                            float iy = ly + hdrH + 26f;
                            drawTxt(c, sName, dx + 16f, iy, 13.5f, Color.rgb(26, 26, 42), Paint.Align.LEFT);
                            iy += 16f;
                            drawTxt(c, sSub, dx + 16f, iy, 11f, Color.rgb(70, 90, 112), Paint.Align.LEFT);
                            iy += 10f;
                            pFill.setColor(Color.argb(190, 140, 168, 196));
                            c.drawRect(dx + 16f, iy, dx + dw - 16f, iy + 1f, pFill);
                            iy += 16f;
                            for (int s = 0; s < statCnt; s++) {
                                int so = 656 + s * 36;
                                String sk = readCstr(shopBytes, so, 12);
                                String sv = readCstr(shopBytes, so + 12, 20);
                                int sd = readLe32(shopBytes, so + 32);
                                drawTxt(c, sk, dx + 16f, iy, 11.5f, Color.rgb(68, 88, 108), Paint.Align.LEFT);
                                int vc = sd > 0 ? Color.rgb(22, 122, 56) : (sd < 0 ? Color.rgb(196, 36, 36) : Color.rgb(26, 26, 42));
                                drawTxt(c, sv, dx + dw - 16f, iy, 11.5f, vc, Paint.Align.RIGHT);
                                iy += 16f;
                            }
                            pFill.setColor(Color.argb(190, 140, 168, 196));
                            c.drawRect(dx + 16f, iy - 6f, dx + dw - 16f, iy - 5f, pFill);
                            iy += 10f;
                            String dUse = sDesc.isEmpty() ? "No description." : sDesc;
                            int maxCh = 32;
                            for (int ln = 0; ln < 4 && !dUse.isEmpty(); ln++) {
                                int cut = Math.min(dUse.length(), maxCh);
                                if (cut < dUse.length()) {
                                    int sp = dUse.lastIndexOf(' ', cut);
                                    if (sp > 6) cut = sp;
                                }
                                drawTxt(c, dUse.substring(0, cut).trim(), dx + 16f, iy + ln * 15f, 11f, Color.rgb(38, 52, 68), Paint.Align.LEFT);
                                dUse = dUse.substring(cut).trim();
                            }
                            String btxt = selPrice > 0 ? (actLbl + " — " + String.format(Locale.US, "%,d", selPrice) + (isPd ? " PD" : " M")) : actLbl;
                            drawRoundBox(c, dx + 8f, ly + dh - 34f, dw - 16f, 26f, 12f,
                                    selCanAct != 0 ? Color.argb(246, 244, 178, 44) : Color.argb(180, 185, 195, 205),
                                    Color.rgb(208, 128, 16), 1.6f);
                            drawTxt(c, btxt, dx + dw * 0.5f, ly + dh - 17f, 12.5f, Color.rgb(26, 26, 42), Paint.Align.CENTER);
                        }
                    }

                    // Clerk SpeechBubble or Confirm Modal
                    String dTxt = readCstr(shopBytes, 496, 160);
                    if (shopViewMode == 1 && dlgAct == 0 && !dTxt.isEmpty()) {
                        drawRoundBox(c, 590f, VH - 100f, 348f, 78f, 12f, Color.argb(240, 248, 252, 255), Color.rgb(42, 52, 72), 2f);
                        drawTxt(c, title, 602f, VH - 80f, 11f, Color.rgb(42, 52, 72), Paint.Align.LEFT);
                        drawTxt(c, dTxt.length() > 46 ? dTxt.substring(0, 46) : dTxt, 602f, VH - 60f, 12.5f, Color.rgb(26, 26, 42), Paint.Align.LEFT);
                    }
                    if (dlgAct > 0) {
                        pFill.setColor(Color.argb(96, 14, 24, 42));
                        c.drawRect(lx, ly, lx + 570f, ly + 496f, pFill);
                        float mw = 320f, mh = 152f, mx = lx + (570f - mw) * 0.5f, my = ly + (lh - mh) * 0.5f;
                        drawRoundBox(c, mx, my, mw, mh, 8f, Color.argb(246, 178, 212, 238), Color.rgb(42, 52, 72), 2f);
                        pFill.setColor(Color.rgb(42, 52, 72));
                        c.drawRect(mx, my, mx + mw, my + 28f, pFill);
                        drawTxt(c, title.isEmpty() ? "CONFIRM" : title, mx + 12f, my + 20f, 13f, Color.WHITE, Paint.Align.LEFT);
                        drawRoundBox(c, mx + 10f, my + 36f, mw - 20f, mh - 80f, 6f, Color.argb(236, 255, 255, 255), Color.rgb(150, 178, 204), 1f);
                        String[] lines = (dTxt.isEmpty() ? "Confirm?" : dTxt).split("\n");
                        for (int ln = 0; ln < Math.min(3, lines.length); ln++) {
                            drawTxt(c, lines[ln], mx + mw * 0.5f, my + 58f + ln * 17f, 12.5f, Color.rgb(26, 26, 42), Paint.Align.CENTER);
                        }
                        float by = my + mh - 36f;
                        if (dlgAct == 2) {
                            float bw = (mw - 30f) * 0.5f;
                            drawRoundBox(c, mx + 10f, by, bw, 26f, 11f,
                                    dlgCur == 0 ? Color.argb(246, 244, 178, 44) : Color.argb(230, 255, 255, 255),
                                    dlgCur == 0 ? Color.rgb(208, 128, 16) : Color.rgb(138, 168, 200), 1.6f);
                            drawTxt(c, "Yes", mx + 10f + bw * 0.5f, by + 18f, 12.5f, Color.rgb(26, 26, 42), Paint.Align.CENTER);
                            drawRoundBox(c, mx + 20f + bw, by, bw, 26f, 11f,
                                    dlgCur == 1 ? Color.argb(246, 244, 178, 44) : Color.argb(230, 255, 255, 255),
                                    dlgCur == 1 ? Color.rgb(208, 128, 16) : Color.rgb(138, 168, 200), 1.6f);
                            drawTxt(c, "No", mx + 20f + bw * 1.5f, by + 18f, 12.5f, Color.rgb(26, 26, 42), Paint.Align.CENTER);
                        } else {
                            drawRoundBox(c, mx + 10f, by, mw - 20f, 26f, 11f, Color.argb(246, 244, 178, 44), Color.rgb(208, 128, 16), 1.6f);
                            drawTxt(c, "OK", mx + mw * 0.5f, by + 18f, 12.5f, Color.rgb(26, 26, 42), Paint.Align.CENTER);
                        }
                    }
                } else {
                    // Fallback Chrome (Guild Counter / Password Machine / Title Collector)
                    String[] facTitles = {
                            "GUILD COUNTER", "STORAGE", "ITEM TRUNK", "WEAPON SHOP", "CUSTOM SHOP",
                            "TITLE COLLECTOR", "PASSWORD MACHINE", "ARMOR SHOP", "ITEM SHOP", "PHOTON COLLECTOR"
                    };
                    String ftitle = (pg >= 0 && pg < facTitles.length) ? facTitles[pg] : "CITY FACILITY";
                    pFill.setColor(Color.rgb(42, 52, 72));
                    c.drawRect(16f, 14f, 576f, 50f, pFill);
                    pFill.setColor(Color.rgb(30, 40, 56));
                    c.drawRect(464f, 14f, 576f, 50f, pFill);
                    pFill.setColor(Color.argb(210, 94, 128, 166));
                    c.drawRect(16f, 14f, 576f, 16f, pFill);
                    pFill.setColor(Color.rgb(20, 28, 42));
                    c.drawRect(16f, 48f, 576f, 50f, pFill);
                    drawTxt(c, ftitle, 28f, 38f, 16.5f, Color.WHITE, Paint.Align.LEFT);

                    float prx = 568f;
                    if (feInts[38] >= 0) {
                        String mStr = String.format(Locale.US, "%,d M", feInts[38]);
                        pText.setTextSize(12.5f);
                        float mw = pText.measureText(mStr) + 18f;
                        prx -= mw;
                        drawRoundBox(c, prx, 21f, mw, 22f, 10f, Color.argb(242, 240, 246, 252), Color.rgb(138, 168, 200), 1.2f);
                        drawTxt(c, mStr, prx + mw * 0.5f, 36.5f, 12.5f, Color.rgb(26, 26, 42), Paint.Align.CENTER);
                        prx -= 6f;
                    }
                    if (feInts[3] > 0) {
                        String bStr = "BAG " + feInts[4] + "/" + feInts[3];
                        pText.setTextSize(11.5f);
                        float bw = pText.measureText(bStr) + 16f;
                        prx -= bw;
                        drawRoundBox(c, prx, 21f, bw, 22f, 10f, Color.argb(230, 26, 46, 74), Color.rgb(122, 160, 192), 1.2f);
                        drawTxt(c, bStr, prx + bw * 0.5f, 36f, 11.5f, Color.rgb(214, 234, 252), Paint.Align.CENTER);
                    }

                    drawRoundBox(c, 16f, 496f, 560f, 34f, 14f, Color.argb(218, 240, 247, 253), Color.rgb(138, 168, 200), 1.4f);
                    drawTxt(c, okLbl + ": SELECT   ·   " + backLbl + ": BACK   ·   L / R: TABS   ·   TAP MENU",
                            296f, 518f, 12f, Color.rgb(26, 36, 56), Paint.Align.CENTER);
                }
            } else if (gs == 12) {
                // Story Visual Novel Cutscene: top-right SKIP / LOG touchable pills
                drawRoundBox(c, vnSkipBtn.left, vnSkipBtn.top, vnSkipBtn.width(), vnSkipBtn.height(), 16f,
                        Color.argb(200, 14, 28, 54), Color.argb(200, 96, 184, 248), 1.6f);
                drawTxt(c, "X  SKIP", vnSkipBtn.centerX(), vnSkipBtn.centerY() + 5f, 13.5f, Color.WHITE, Paint.Align.CENTER);
                drawRoundBox(c, vnLogBtn.left, vnLogBtn.top, vnLogBtn.width(), vnLogBtn.height(), 16f,
                        Color.argb(200, 14, 28, 54), Color.argb(200, 96, 184, 248), 1.6f);
                drawTxt(c, "Y  LOG", vnLogBtn.centerX(), vnLogBtn.centerY() + 5f, 13.5f, Color.WHITE, Paint.Align.CENTER);
            } else if (gs == 1) {
                if (hud <= 0) {
                    // Live Field/City Gameplay HUD[0]: crisp extracted DS Engine B widgets + native Party & Target cards!
                    boolean mapExpanded = (hasFieldMap && fmapHdr[0] != 0);
                    tmpSrc.set(0, 2, 128, 60);
                    tmpDst.set(12f, 10f, 12f + 256f, 10f + 116f);
                    c.drawBitmap(eng1AlphaBmp, tmpSrc, tmpDst, crispPaint);

                    if (!mapExpanded) {
                        tmpSrc.set(128, 96, 226, 192);
                        tmpDst.set(VW - 144f - 12f, 10f, VW - 12f, 10f + 141f);
                        c.drawBitmap(eng1AlphaBmp, tmpSrc, tmpDst, crispPaint);
                    }

                    tmpSrc.set(128, 2, 256, 60);
                    tmpDst.set(VW - 256f - 12f, VH - 116f - 12f, VW - 12f, VH - 12f);
                    c.drawBitmap(eng1AlphaBmp, tmpSrc, tmpDst, crispPaint);

                    // Positional Action Palette button badges (Xbox: X/A/B, PS: □/×/○, Switch: Y/B/A, Pos: W/S/E)
                    {
                        boolean isP2 = (feInts[46] == 1);
                        int badgeFill = isP2 ? Color.argb(235, 68, 38, 12) : Color.argb(235, 18, 32, 58);
                        int badgeRing = isP2 ? Color.rgb(248, 184, 48) : Color.rgb(124, 208, 255);
                        String[] palBtns = {westLbl, southLbl, eastLbl};
                        float[] bx = {VW * 0.754f, VW * 0.821f, VW * 0.888f};
                        float[] by = {VH * 0.893f, VH * 0.945f, VH * 0.893f};
                        for (int bi = 0; bi < 3; bi++) {
                            drawRoundBox(c, bx[bi] - 10f, by[bi] - 10f, 20f, 20f, 10f, badgeFill, badgeRing, 1.5f);
                            drawTxt(c, palBtns[bi], bx[bi], by[bi] + 4.5f, 11.5f, Color.WHITE, Paint.Align.CENTER);
                        }
                    }

                    // Native Party Member HP Bars (Kai, Sarisa, Ogi, Reve, Co-op allies) below Player Status HUD
                    {
                        int pcnt = Math.max(0, Math.min(3, feInts[82]));
                        int[] allyCols = { Color.rgb(255, 120, 184), Color.rgb(255, 214, 88), Color.rgb(96, 242, 148) };
                        float px0 = 12f, py0 = 134f, cw = 212f, rh = 30f, rgap = 5f;
                        for (int pi = 0; pi < pcnt; pi++) {
                            int b = 83 + pi * 4;
                            int mhp = Math.max(1, feInts[b + 1]);
                            int hp = Math.max(0, Math.min(feInts[b + 0], mhp));
                            int pflags = feInts[b + 2];
                            int pct = (hp * 100) / mhp;
                            boolean isKo = (hp == 0 && feInts[b + 1] > 0);
                            boolean isAway = (pflags != 0 && !isKo);
                            String aname = readCstr(feNames, 160 + pi * 16, 16);
                            if (aname.isEmpty()) aname = "ALLY";
                            float ry = py0 + pi * (rh + rgap);

                            drawRoundBox(c, px0, ry, cw, rh, 4f,
                                    Color.argb(isAway ? 172 : 216, 12, 26, 52),
                                    isKo ? Color.argb(215, 220, 72, 82) : Color.argb(205, 104, 178, 232), 1.3f);
                            pFill.setColor(allyCols[pi]);
                            pFill.setAlpha(isAway ? 140 : 242);
                            c.drawRect(px0 + 1f, ry + 1f, px0 + 5f, ry + rh - 1f, pFill);
                            pFill.setAlpha(255);

                            drawTxt(c, aname, px0 + 10f, ry + 13.5f, 11f,
                                    isKo ? Color.rgb(255, 148, 148) : (isAway ? Color.rgb(176, 202, 228) : Color.rgb(238, 248, 255)),
                                    Paint.Align.LEFT);
                            String valStr = isKo ? "KO" : (isAway ? "AWAY" : (hp + "/" + feInts[b + 1]));
                            drawTxt(c, valStr, px0 + cw - 7f, ry + 13.5f, 10f,
                                    isKo ? Color.rgb(255, 110, 110) : (pct <= 25 ? Color.rgb(255, 128, 118) : Color.rgb(204, 232, 255)),
                                    Paint.Align.RIGHT);

                            float bx = px0 + 10f, bw = cw - 17f, bh = 6f, by = ry + rh - 9.5f;
                            pFill.setColor(Color.argb(235, 8, 16, 30));
                            c.drawRect(bx, by, bx + bw, by + bh, pFill);
                            float fw = (bw * pct) / 100f;
                            if (fw > 0f) {
                                int hc = (pct <= 25) ? Color.rgb(245, 74, 82)
                                        : (pct <= 50 ? Color.rgb(248, 196, 64) : Color.rgb(68, 232, 132));
                                pFill.setColor(hc);
                                pFill.setAlpha(isAway ? 150 : 245);
                                c.drawRect(bx, by, bx + fw, by + bh, pFill);
                                pFill.setAlpha(255);
                            }
                            pStroke.setColor(Color.argb(180, 84, 146, 198));
                            pStroke.setStrokeWidth(1f);
                            c.drawRect(bx, by, bx + bw, by + bh, pStroke);
                        }
                    }

                    // Bottom-Left: Native Target / Enemy / Dropped Item / Object / NPC Info HUD (never sliced from VRAM!)
                    {
                        int tmode = feInts[79];
                        String tname = (tmode > 0) ? readCstr(feNames, 64, 32) : "";
                        if (tmode > 0 && !tname.isEmpty()) {
                            int tattr = feInts[80];
                            int textra = feInts[81];
                            String tdesc = readCstr(feNames, 96, 64);
                            boolean hasDesc = !tdesc.isEmpty();
                            float cw = 314f, hdrH = 20f, ch = hdrH + (hasDesc ? 52f : 30f);
                            float tx0 = 12f, ty0 = VH - ch - 12f;

                            int acc = Color.rgb(96, 204, 255);
                            String tag = "TARGET";
                            String pill = "";
                            int pCol = Color.rgb(110, 200, 255);
                            if (tmode == 1) {
                                acc = Color.rgb(248, 92, 92); tag = "ENEMY";
                                if (tattr == 0)      { pill = "NATIVE";  pCol = Color.rgb(96, 232, 132); }
                                else if (tattr == 1) { pill = "BEAST";   pCol = Color.rgb(255, 188, 72); }
                                else if (tattr == 2) { pill = "MACHINE"; pCol = Color.rgb(96, 216, 255); }
                                else if (tattr == 3) { pill = "DARK";    pCol = Color.rgb(196, 120, 255); }
                            } else if (tmode == 3) {
                                if (tattr == 4) { acc = Color.rgb(255, 212, 72); tag = "MESETA"; }
                                else {
                                    if (tattr == 0)      { tag = "WEAPON"; acc = Color.rgb(255, 144, 76); }
                                    else if (tattr == 1) { tag = "ARMOR";  acc = Color.rgb(104, 184, 255); }
                                    else if (tattr == 2) { tag = "UNIT";   acc = Color.rgb(188, 136, 255); }
                                    else                 { tag = "ITEM";   acc = Color.rgb(84, 232, 168); }
                                    if (textra > 1) { pill = "x" + textra; pCol = acc; }
                                }
                            } else if (tmode == 2) { acc = Color.rgb(92, 214, 255); tag = "OBJECT"; }
                            else if (tmode == 4)   { acc = Color.rgb(112, 242, 182); tag = "INTERACT"; }

                            drawRoundBox(c, tx0, ty0, cw, ch, 4f, Color.argb(226, 10, 22, 46), acc, 1.5f);
                            pFill.setColor(Color.argb(232, 18, 40, 78));
                            c.drawRect(tx0 + 1f, ty0 + 1f, tx0 + cw - 1f, ty0 + hdrH, pFill);
                            pFill.setColor(acc);
                            c.drawRect(tx0 + 1f, ty0 + 1f, tx0 + 5f, ty0 + ch - 1f, pFill);
                            drawTxt(c, tag, tx0 + 11f, ty0 + 14f, 10.5f, acc, Paint.Align.LEFT);

                            if (!pill.isEmpty()) {
                                pText.setTextSize(10f);
                                float ppw = pText.measureText(pill) + 12f;
                                float ppx = tx0 + cw - ppw - 6f;
                                drawRoundBox(c, ppx, ty0 + 3f, ppw, hdrH - 6f, 3f, Color.argb(230, 14, 28, 54), pCol, 1f);
                                drawTxt(c, pill, ppx + ppw * 0.5f, ty0 + 13.5f, 10f, pCol, Paint.Align.CENTER);
                            }

                            drawTxt(c, tname, tx0 + 11f, ty0 + hdrH + 17f, 13.5f, Color.rgb(246, 250, 255), Paint.Align.LEFT);
                            if (hasDesc) {
                                int maxC = 44;
                                String l1 = tdesc, l2 = "";
                                if (tdesc.length() > maxC) {
                                    int brk = maxC;
                                    while (brk > 8 && tdesc.charAt(brk) != ' ') brk--;
                                    if (brk <= 8) brk = maxC;
                                    l1 = tdesc.substring(0, brk).trim();
                                    l2 = tdesc.substring(brk).trim();
                                    if (l2.length() > maxC) l2 = l2.substring(0, maxC - 3) + "...";
                                }
                                drawTxt(c, l1, tx0 + 11f, ty0 + hdrH + 33f, 10.5f, Color.rgb(186, 224, 252), Paint.Align.LEFT);
                                if (!l2.isEmpty()) {
                                    drawTxt(c, l2, tx0 + 11f, ty0 + hdrH + 46f, 10.5f, Color.rgb(186, 224, 252), Paint.Align.LEFT);
                                }
                            }
                        }
                    }

                    // Character Name shelf
                    if (feInts[34] > 0) {
                        int as = feInts[5];
                        String pname = (as >= 0 && as < 3) ? readCstr(feNames, 16 + as * 16, 16) : "";
                        if (pname.isEmpty()) pname = "HUNTER";
                        String shelf = pname;
                        pText.setTextSize(12.5f);
                        float sw = pText.measureText(shelf) + 20f;
                        drawRoundBox(c, 174f, 9f, sw, 22f, 6f,
                                Color.argb(218, 18, 36, 66), Color.argb(195, 114, 184, 236), 1.4f);
                        drawTxt(c, shelf, 184f, 24.5f, 12.5f, Color.rgb(236, 248, 255), Paint.Align.LEFT);
                    }

                    // Adapted SELECT Map Overlay: replaces compact corner radar with Zone Radar (city/boss) or Grid+Radar (dungeons)
                    if (mapExpanded) {
                        boolean isGrid = fmapHdr[1] != 0;
                        float hdrH = 24f, ftrH = 18f;
                        if (!isGrid) {
                            float rw = 216f, rh = (rw * 96f) / 98f, inner = 10f;
                            float pw = rw + inner * 2f, ph = hdrH + rh + ftrH + inner * 2f;
                            float px = (VW - pw) * 0.5f, py = (VH - ph) * 0.5f;
                            drawRoundBox(c, px, py, pw, ph, 5f,
                                    Color.argb(182, 8, 22, 48), Color.argb(220, 108, 208, 255), 1.6f);
                            drawRoundBox(c, px + 1f, py + 1f, pw - 2f, hdrH, 4f,
                                    Color.argb(208, 16, 44, 88), 0, 0f);
                            drawTxt(c, "ZONE RADAR", px + 9f, py + 16.5f, 11.5f, Color.rgb(228, 246, 255), Paint.Align.LEFT);
                            drawTxt(c, "N", px + pw - 9f, py + 16.5f, 11.5f, Color.rgb(255, 224, 112), Paint.Align.RIGHT);
                            tmpSrc.set(128, 96, 226, 192);
                            tmpDst.set(px + inner, py + hdrH + inner, px + inner + rw, py + hdrH + inner + rh);
                            c.drawBitmap(eng1AlphaBmp, tmpSrc, tmpDst, crispPaint);
                            drawTxt(c, "SELECT: COMPACT", px + pw - 9f, py + ph - 5f, 9.5f,
                                    Color.argb(235, 178, 224, 255), Paint.Align.RIGHT);
                        } else {
                            int rcnt = Math.max(0, Math.min(36, fmapHdr[2]));
                            int minCol = fmapHdr[5], maxCol = fmapHdr[6];
                            int minRow = fmapHdr[7], maxRow = fmapHdr[8];
                            int yaw = fmapHdr[9];
                            int cols = Math.max(1, maxCol - minCol + 1);
                            int rows = Math.max(1, maxRow - minRow + 1);
                            float padX = 14f, radW = 154f, radH = (radW * 96f) / 98f;
                            float cell = 38f, gap = 10f;
                            while (cell > 14f) {
                                float gw = cols * cell + (cols - 1) * gap;
                                float gh = rows * cell + (rows - 1) * gap;
                                if (gw <= 380f && gh <= 290f) break;
                                cell -= 2f;
                                gap = Math.max(4f, cell * 0.28f);
                            }
                            float gridW = cols * cell + (cols - 1) * gap;
                            float gridH = rows * cell + (rows - 1) * gap;
                            float paneGw = Math.max(156f, gridW);
                            float contentH = Math.max(gridH, radH);
                            float pw = padX + paneGw + padX + radW + padX;
                            float ph = hdrH + padX + contentH + padX + ftrH;
                            float px = (VW - pw) * 0.5f, py = (VH - ph) * 0.5f;
                            float gx0 = px + padX + (paneGw - gridW) * 0.5f;
                            float gy0 = py + hdrH + padX + (contentH - gridH) * 0.5f;

                            drawRoundBox(c, px, py, pw, ph, 5f,
                                    Color.argb(176, 8, 20, 44), Color.argb(218, 108, 208, 255), 1.6f);
                            drawRoundBox(c, px + 1f, py + 1f, pw - 2f, hdrH, 4f,
                                    Color.argb(205, 16, 42, 84), 0, 0f);
                            drawTxt(c, "AREA MAP (" + rcnt + ")", px + 9f, py + 16.5f, 11.5f,
                                    Color.rgb(228, 246, 255), Paint.Align.LEFT);

                            float fy = py + ph - 5f;
                            pFill.setColor(Color.rgb(72, 245, 168)); c.drawRect(px + 9f, fy - 7f, px + 15f, fy - 1f, pFill);
                            drawTxt(c, "OPEN", px + 17f, fy, 9.5f, Color.argb(225, 178, 224, 255), Paint.Align.LEFT);
                            pFill.setColor(Color.rgb(255, 76, 92));  c.drawRect(px + 51f, fy - 7f, px + 57f, fy - 1f, pFill);
                            drawTxt(c, "LOCK", px + 59f, fy, 9.5f, Color.argb(225, 178, 224, 255), Paint.Align.LEFT);
                            pFill.setColor(Color.rgb(255, 210, 76)); c.drawRect(px + 93f, fy - 7f, px + 99f, fy - 1f, pFill);
                            drawTxt(c, "KEY", px + 101f, fy, 9.5f, Color.argb(225, 178, 224, 255), Paint.Align.LEFT);
                            drawTxt(c, "SELECT: COMPACT", px + pw - 9f, fy, 9.5f,
                                    Color.argb(235, 178, 224, 255), Paint.Align.RIGHT);

                            int[] pCols = {
                                    Color.WHITE, Color.rgb(255, 120, 184),
                                    Color.rgb(255, 228, 94), Color.rgb(92, 255, 141)
                            };
                            float dw = Math.max(4f, cell * 0.30f);
                            float bhalf = (gap + 2f) * 0.5f + 1f;
                            for (int ri = 0; ri < rcnt; ri++) {
                                int o = ri * 8;
                                int col = fmapRooms[o];
                                int row = fmapRooms[o + 1];
                                int flags = fmapRooms[o + 2] & 0xff;
                                int doors = fmapRooms[o + 3] & 0xff;
                                int adir  = fmapRooms[o + 4] & 0xff;
                                int pmask = fmapRooms[o + 5] & 0xff;
                                float rx = gx0 + (col - minCol) * (cell + gap);
                                float ry = gy0 + (row - minRow) * (cell + gap);
                                boolean isCur = (flags & 0x01) != 0;

                                for (int d = 0; d < 4; d++) {
                                    int ds = (doors >> (d * 2)) & 3;
                                    if (ds == 0) continue;
                                    int dc = (ds == 1) ? Color.argb(240, 72, 245, 168)
                                            : (ds == 2 ? Color.argb(245, 255, 76, 92) : Color.argb(245, 255, 210, 76));
                                    pFill.setColor(dc);
                                    if (d == 0)      c.drawRect(rx + (cell - dw) * 0.5f, ry - bhalf, rx + (cell + dw) * 0.5f, ry + 1f, pFill);
                                    else if (d == 1) c.drawRect(rx + cell - 1f, ry + (cell - dw) * 0.5f, rx + cell + bhalf, ry + (cell + dw) * 0.5f, pFill);
                                    else if (d == 2) c.drawRect(rx + (cell - dw) * 0.5f, ry + cell - 1f, rx + (cell + dw) * 0.5f, ry + cell + bhalf, pFill);
                                    else             c.drawRect(rx - bhalf, ry + (cell - dw) * 0.5f, rx + 1f, ry + (cell + dw) * 0.5f, pFill);
                                }

                                drawRoundBox(c, rx, ry, cell, cell, 3f,
                                        isCur ? Color.argb(208, 56, 178, 255) : Color.argb(156, 26, 94, 168),
                                        isCur ? Color.argb(250, 240, 252, 255) : Color.argb(215, 114, 208, 255),
                                        isCur ? 2.0f : 1.3f);

                                float mk = Math.max(4f, cell * 0.26f);
                                if ((flags & 0x02) != 0) {
                                    pFill.setColor(Color.argb(245, 255, 186, 66));
                                    c.drawRect(rx + cell - mk - 3f, ry + 3f, rx + cell - 3f, ry + 3f + mk, pFill);
                                }
                                if ((flags & 0x04) != 0) {
                                    pStroke.setColor(Color.argb(240, 88, 255, 178));
                                    pStroke.setStrokeWidth(1.5f);
                                    c.drawRect(rx + 3f, ry + 3f, rx + 3f + mk, ry + 3f + mk, pStroke);
                                }
                                if ((flags & 0x18) != 0) {
                                    pFill.setColor((flags & 0x08) != 0 ? Color.argb(250, 255, 118, 56) : Color.argb(245, 96, 242, 255));
                                    float aw = mk + 2f;
                                    if (adir == 0)      c.drawRect(rx + (cell - aw) * 0.5f, ry + 2f, rx + (cell + aw) * 0.5f, ry + 6f, pFill);
                                    else if (adir == 1) c.drawRect(rx + cell - 6f, ry + (cell - aw) * 0.5f, rx + cell - 2f, ry + (cell + aw) * 0.5f, pFill);
                                    else if (adir == 2) c.drawRect(rx + (cell - aw) * 0.5f, ry + cell - 6f, rx + (cell + aw) * 0.5f, ry + cell - 2f, pFill);
                                    else                c.drawRect(rx + 2f, ry + (cell - aw) * 0.5f, rx + 6f, ry + (cell + aw) * 0.5f, pFill);
                                }
                                if ((flags & 0x20) != 0) {
                                    pFill.setColor(Color.argb(240, 96, 255, 148));
                                    c.drawRect(rx + 3f, ry + cell - mk - 2f, rx + 3f + mk, ry + cell - 2f, pFill);
                                }

                                float dot = Math.max(4f, cell * 0.20f);
                                if (isCur) {
                                    float cx = rx + cell * 0.5f, cy = ry + cell * 0.5f;
                                    double rad = (yaw & 0xffff) * (Math.PI * 2.0 / 65536.0);
                                    float sx = (float)Math.sin(rad), sy = -(float)Math.cos(rad);
                                    pFill.setColor(Color.WHITE);
                                    c.drawRect(cx - dot * 0.5f, cy - dot * 0.5f, cx + dot * 0.5f, cy + dot * 0.5f, pFill);
                                    pFill.setColor(Color.rgb(255, 234, 96));
                                    c.drawRect(cx + sx * dot - 2f, cy + sy * dot - 2f, cx + sx * dot + 2f, cy + sy * dot + 2f, pFill);
                                    pFill.setColor(Color.rgb(255, 210, 64));
                                    c.drawRect(cx + sx * (dot + 4f) - 1.5f, cy + sy * (dot + 4f) - 1.5f, cx + sx * (dot + 4f) + 1.5f, cy + sy * (dot + 4f) + 1.5f, pFill);
                                }
                                int pslot = 0;
                                for (int p = 1; p < 4; p++) {
                                    if ((pmask & (1 << p)) == 0) continue;
                                    pFill.setColor(pCols[p]);
                                    float dx = rx + 4f + pslot * (dot + 2f);
                                    float dy = ry + cell - dot - 3f;
                                    c.drawRect(dx, dy, dx + dot, dy + dot, pFill);
                                    pslot++;
                                }
                            }

                            // Side-by-side live Room Radar inset
                            float rx0 = px + padX + paneGw + padX;
                            float ry0 = py + hdrH + padX + (contentH - radH) * 0.5f;
                            pFill.setColor(Color.argb(140, 92, 178, 232));
                            c.drawRect(rx0 - padX * 0.5f, py + hdrH + 6f, rx0 - padX * 0.5f + 1f, py + ph - ftrH - 6f, pFill);
                            tmpSrc.set(128, 96, 226, 192);
                            tmpDst.set(rx0, ry0, rx0 + radW, ry0 + radH);
                            c.drawBitmap(eng1AlphaBmp, tmpSrc, tmpDst, crispPaint);
                            drawTxt(c, "N", rx0 + radW - 4f, ry0 + 11f, 10f, Color.rgb(255, 224, 112), Paint.Align.RIGHT);
                        }
                    }
                } else if (hud == 1) {
                    // PSO L-Shaped Start Menu
                    drawPsoLFrame(c);
                    drawPsoStatusCard(c, 10f, 10f, 206f, 82f);

                    int smState = feInts[56];
                    int cur = (smState == 2) ? feInts[57] : feInts[58];
                    int cnt = Math.max(0, Math.min(9, feInts[59]));
                    float listY = 100f;
                    if (smState == 5 || smState == 9 || smState == 10) {
                        drawRoundBox(c, 10f, listY, 206f, 24f, 5f,
                                Color.argb(235, 30, 82, 148), Color.argb(200, 108, 188, 248), 1.2f);
                        drawTxt(c, smState == 5 ? "QUEST" : "SYSTEM", 20f, listY + 16.5f, 13f, Color.WHITE, Paint.Align.LEFT);
                        listY += 30f;
                    }
                    float rowH = 31f;
                    drawRoundBox(c, 10f, listY, 206f, Math.max(40f, cnt * rowH + 10f), 8f,
                            Color.argb(232, 12, 26, 52), Color.argb(210, 74, 160, 224), 1.6f);
                    String curDesc = "Select a menu option.";
                    for (int i = 0; i < cnt; i++) {
                        int id = feInts[60 + i];
                        boolean en = feInts[69 + i] != 0;
                        String lbl = (id >= 0 && id < SM_META.length) ? SM_META[id][0] : ("Menu " + id);
                        String desc = (id >= 0 && id < SM_META.length) ? SM_META[id][1] : lbl;
                        boolean sel = (i == cur);
                        if (sel) curDesc = desc;
                        float ry = listY + 5f + i * rowH;
                        if (sel) {
                            drawRoundBox(c, 15f, ry, 196f, rowH - 3f, 5f,
                                    Color.argb(242, 232, 136, 18), Color.argb(255, 255, 214, 104), 1.5f);
                        }
                        int tc = sel ? Color.WHITE : (en ? Color.rgb(220, 238, 255) : Color.argb(120, 140, 165, 195));
                        drawTxt(c, lbl, 24f, ry + 20f, 14f, tc, Paint.Align.LEFT);
                        if (sel) drawTxt(c, "▸", 202f, ry + 20f, 14f, Color.WHITE, Paint.Align.RIGHT);
                    }
                    // Description box in bottom-left dock
                    float descY = Math.max(listY + cnt * rowH + 18f, 424f);
                    if (descY + 46f < VH - 36f) {
                        drawRoundBox(c, 10f, descY, 206f, 66f, 8f,
                                Color.argb(232, 12, 26, 52), Color.argb(190, 74, 160, 224), 1.4f);
                        drawTxt(c, curDesc.substring(0, Math.min(28, curDesc.length())),
                                18f, descY + 24f, 11.5f, Color.rgb(210, 232, 255), Paint.Align.LEFT);
                        if (curDesc.length() > 28) {
                            drawTxt(c, curDesc.substring(28).trim(),
                                    18f, descY + 44f, 11.5f, Color.rgb(210, 232, 255), Paint.Align.LEFT);
                        }
                    }

                    int as = feInts[5];
                    int cid = (as >= 0 && as < 3) ? feInts[16 + as * 5 + 1] : 0;
                    String pcls = (cid >= 0 && cid < CLASS_NAMES.length) ? CLASS_NAMES[cid] : "Hunter";
                    drawPsoInfoPanel(c, 694f, 264f, 254f, 238f, pcls);
                    drawRoundBox(c, smSettingsBtn.left, smSettingsBtn.top, smSettingsBtn.width(), smSettingsBtn.height(), 7f,
                            Color.argb(232, 24, 62, 114), Color.argb(220, 118, 198, 255), 1.5f);
                    drawTxt(c, northLbl + ": PORT SETTINGS", smSettingsBtn.centerX(), smSettingsBtn.centerY() + 5f,
                            12.5f, Color.WHITE, Paint.Align.CENTER);
                    drawHintBar(c, "↑↓: NAVIGATE   ·   " + okLbl + ": SELECT   ·   " + backLbl + "/START: CLOSE   ·   L/R: INFO   ·   " + northLbl + ": SETTINGS");
                } else if (hud == 7) {
                    // Death / Incapacitated Revive Dialog (HUD[7]) in Single-Screen Mode
                    drawPsoStatusCard(c, 10f, 10f, 208f, 82f);
                    float mw = 436f, mh = 188f;
                    float mx = (VW - mw) * 0.5f, my = (VH - mh) * 0.5f - 10f;
                    drawGlassWindow(c, mx, my, mw, mh, "INCAPACITATED");
                    drawRoundBox(c, mx + 14f, my + 50f, mw - 28f, 76f, 8f,
                            Color.argb(242, 246, 251, 255), Color.rgb(184, 92, 96), 1.4f);
                    drawTxt(c, "Your HP has reached 0.", mx + mw * 0.5f, my + 80f, 15.5f, Color.rgb(168, 28, 36), Paint.Align.CENTER);
                    drawTxt(c, "Return to the city medical center to recover.", mx + mw * 0.5f, my + 106f, 13f, Color.rgb(34, 56, 86), Paint.Align.CENTER);
                    drawGlassPill(c, mx + 98f, my + 136f, mw - 196f, 38f, true, "RETURN TO CITY", "", "");
                    drawHintBar(c, okLbl + ": RETURN TO CITY");
                } else if (hasSubmenu && (hud == 3 || hud == 4 || hud == 5 || hud == 6 || hud == 11 || hud == 12)) {
                    drawNativeSubmenu(c, hud, okLbl, backLbl);
                } else if (hud != 19) {
                    // Remaining Start Menu Submenus (Quest Info / Quest / Party / Event): Clean L-Frame + Despeckled eng1Alpha
                    drawPsoLFrame(c);
                    drawPsoStatusCard(c, 10f, 10f, 206f, 82f);
                    drawRoundBox(c, 10f, 102f, 206f, 28f, 6f,
                            Color.argb(235, 28, 76, 138), Color.argb(200, 108, 188, 248), 1.4f);
                    drawTxt(c, hudSubLabel(hud).toUpperCase(Locale.US), 20f, 121f, 14f, Color.WHITE, Paint.Align.LEFT);

                    for (int[] b : getStartSubmenuBlits(hud)) {
                        tmpSrc.set(b[0], b[1], b[0] + b[2], b[1] + b[3]);
                        tmpDst.set(b[4], b[5], b[4] + b[6], b[5] + b[7]);
                        c.drawBitmap(eng1AlphaBmp, tmpSrc, tmpDst, crispPaint);
                    }
                    drawHintBar(c, "D-PAD / TAP: NAVIGATE   ·   " + okLbl + ": SELECT   ·   " + backLbl + ": BACK   ·   START: CLOSE");
                }
            } else if (gs != 14 && swapLcd) {
                // Fallback transparent DS sub-screen overlay for uncommon screens (e.g. Visual Chat)
                c.restore();
                c.drawBitmap(eng1AlphaBmp, null, botRect, crispPaint);
                return;
            }

            if (showFps) {
                String fstr = String.format(Locale.US, "%.1f FPS · %dx · %s", measuredFps, resScale, gpuActiveTag(activeGpuBackend));
                float fy = (gs == 1 && hud <= 0 && feInts[78] != 0) ? (VH - 172f) : (VH - 66f);
                drawRoundBox(c, 12f, fy, 152f, 24f, 6f,
                        Color.argb(180, 10, 20, 38), Color.argb(170, 74, 168, 234), 1.2f);
                drawTxt(c, fstr, 88f, fy + 16.5f, 11.5f, Color.rgb(154, 244, 198), Paint.Align.CENTER);
            }
            c.restore();
        }

        private void drawPill(Canvas c, RectF r, String text, int fillA, int strokeA, int textA) {
            uiFill.setColor(Color.argb(fillA, 22, 34, 54));
            uiStroke.setColor(Color.argb(strokeA, 56, 189, 248));
            uiText.setColor(Color.argb(textA, 226, 236, 248));
            c.drawRoundRect(r, 10f, 10f, uiFill);
            c.drawRoundRect(r, 10f, 10f, uiStroke);
            c.drawText(text, r.centerX(), r.centerY() + uiText.getTextSize() * 0.35f, uiText);
        }

        private void drawFrame() {
            Canvas c = (Build.VERSION.SDK_INT >= 26)
                    ? getHolder().lockHardwareCanvas()
                    : getHolder().lockCanvas();
            if (c != null) {
                try {
                    layoutRects(c.getWidth(), c.getHeight());
                    c.drawColor(Color.rgb(11, 15, 24));
                    boolean swap = nativeGetSwapLcd() != 0;
                    if (singleScreen) {
                        drawSingleScreen(c, swap);
                    } else if (secondaryPres != null) {
                        Paint topP = (resScale <= 1) ? crispPaint : bmpPaint;
                        c.drawBitmap(swap ? eng0Bmp : eng1Bmp, null, topRect, topP);
                        secondaryPres.drawBottomBitmap(swap ? eng1Bmp : eng0Bmp);
                    } else {
                        Paint topP = (resScale <= 1) ? crispPaint : bmpPaint;
                        c.drawBitmap(swap ? eng0Bmp : eng1Bmp, null, topRect, topP);
                        c.drawBitmap(swap ? eng1Bmp : eng0Bmp, null, botRect, crispPaint);
                    }

                    // Keep top utility pills super unobtrusive when physical gamepad is active!
                    int fillA = showOverlay ? 115 : 64;
                    int strokeA = showOverlay ? 175 : 95;
                    int textA = showOverlay ? 225 : 145;
                    drawPill(c, resBtn, resScale + "x", fillA, strokeA, textA);
                    String modeLbl = singleScreen ? (aspectMode == 0 ? "FIT" : ASPECT_LABELS[aspectMode]) : "DUAL";
                    drawPill(c, modeBtn, modeLbl, fillA, strokeA, textA);
                    if (singleScreen) {
                        drawPill(c, swapBtn, singleSwapped ? "MAIN" : "SWAP", fillA, strokeA, textA);
                    }
                    drawPill(c, toggleBtn, "PAD", fillA, strokeA, textA);

                    if (showOverlay) {
                        uiFill.setColor(Color.argb(95, 30, 41, 59));
                        uiStroke.setColor(Color.argb(170, 56, 189, 248));
                        uiText.setColor(Color.argb(220, 226, 232, 240));
                        for (int i = 0; i < vBtns.length; i++) {
                            RectF r = vBtns[i];
                            c.drawRoundRect(r, 14f, 14f, uiFill);
                            c.drawRoundRect(r, 14f, 14f, uiStroke);
                            c.drawText(vLabels[i], r.centerX(), r.centerY() + uiText.getTextSize() * 0.35f, uiText);
                        }
                    }
                } finally {
                    getHolder().unlockCanvasAndPost(c);
                }
            }
        }

        private long paceVBlank(long nextNs, long vblankNs) {
            nextNs += vblankNs;
            long sleepNs = nextNs - System.nanoTime();
            if (sleepNs > 1000000L) {
                try { Thread.sleep(sleepNs / 1000000L, (int) (sleepNs % 1000000L)); }
                catch (InterruptedException ignored) {}
            } else if (sleepNs < -vblankNs * 4) {
                nextNs = System.nanoTime();
            }
            return nextNs;
        }

        void stopLoop() {
            running = false;
            if (audioThread != null) {
                try { audioThread.join(1000); } catch (InterruptedException ignored) {}
                audioThread = null;
            }
            if (renderThread != null) {
                try { renderThread.join(1000); } catch (InterruptedException ignored) {}
                renderThread = null;
            }
        }

        @Override
        public void run() {
            int rc = nativeInit(romFile.getAbsolutePath(), saveFile.getAbsolutePath());
            if (rc != 0) {
                runOnUiThread(() -> showSetupUi("Failed to boot ROM (error " + rc + "). Please choose Phantasy Star 0 (USA).nds again."));
                return;
            }
            activeBaseW = computeBaseW(surfaceW, surfaceH);
            activeEng0Scale = resScale;
            if (eng0Bmp.getWidth() != activeBaseW * activeEng0Scale || eng0Bmp.getHeight() != DS_H * activeEng0Scale) {
                Bitmap old = eng0Bmp;
                eng0Bmp = Bitmap.createBitmap(activeBaseW * activeEng0Scale, DS_H * activeEng0Scale, Bitmap.Config.ARGB_8888);
                old.recycle();
            }
            nativeSetBaseWidth(activeBaseW);
            nativeSetScale(activeEng0Scale);
            nativeSetSingleMode(singleScreen ? 1 : 0, singleSwapped ? 1 : 0);
            nativeSetFpsMode(fpsMode);
            nativeSetCameraOpts(camAutoFollow ? 1 : 0, camRstickSens);
            nativeSetControlOpts(confirmSouth ? 1 : 0, liveMenuWalk ? 1 : 0);
            int appliedGpu = pendingGpuBackend;
            activeGpuBackend = nativeSetRenderer(appliedGpu);
            startAudioThread();

            final long vblankNs = 16666667L;
            long nextNs = System.nanoTime();
            long fpsT0 = nextNs;
            int fpsFrames = 0;
            int stepCount = 0;

            while (running) {
                if (pendingGpuBackend != appliedGpu) {
                    appliedGpu = pendingGpuBackend;
                    activeGpuBackend = nativeSetRenderer(appliedGpu);
                }
                int wantScale = pendingScale;
                // Shops / Quest Counter / Bank (GS 8) have zero 3D polygons — force >=2x so DS text never blurs at 1x!
                int effScale = (singleScreen && !singleSwapped && curGs == 8 && wantScale < 2) ? 2 : wantScale;
                int wantBaseW = computeBaseW(surfaceW, surfaceH);
                if (wantScale != resScale || effScale != activeEng0Scale || wantBaseW != activeBaseW) {
                    resScale = wantScale;
                    activeEng0Scale = effScale;
                    activeBaseW = wantBaseW;
                    Bitmap old = eng0Bmp;
                    eng0Bmp = Bitmap.createBitmap(activeBaseW * activeEng0Scale, DS_H * activeEng0Scale, Bitmap.Config.ARGB_8888);
                    old.recycle();
                    nativeSetBaseWidth(activeBaseW);
                    nativeSetScale(activeEng0Scale);
                }
                nativeSetSingleMode(singleScreen ? 1 : 0, singleSwapped ? 1 : 0);

                int effLo = padLoMask | vpadLoMask;
                int effXy = padXyMask | vpadXyMask;
                // Context-aware South/East mapping: positional combat Action Palette, confirmSouth in menus & inline shops!
                boolean inCombatPalette = (curGs == 1 && curHudId <= 0 && !singleSwapped && shopViewMode == 0);
                if (inCombatPalette) {
                    if (physEastDown)  effLo |= (1 << 0); // East  -> DS A (Right octagon)
                    if (physSouthDown) effLo |= (1 << 1); // South -> DS B (Middle octagon)
                } else if (confirmSouth) {
                    if (physSouthDown) effLo |= (1 << 0); // South -> DS A (Confirm)
                    if (physEastDown)  effLo |= (1 << 1); // East  -> DS B (Cancel)
                } else {
                    if (physEastDown)  effLo |= (1 << 0); // East  -> DS A (Confirm)
                    if (physSouthDown) effLo |= (1 << 1); // South -> DS B (Cancel)
                }
                boolean fastSkipIntro = false;
                if (skipIntro && !skipIntroDone) {
                    if (curGs == 14) {
                        fastSkipIntro = true;
                        if ((stepCount % 8) < 3) effLo |= (1 << 3) | (1 << 0); // Start + A
                    } else if (curGs >= 0 && stepCount > 10) {
                        skipIntroDone = true;
                    }
                }
                if (pulseFrames > 0) {
                    pulseFrames--;
                    effLo |= pulseLoMask;
                    effXy |= pulseXyMask;
                }
                if (singleScreen && !singleSwapped && (curGs == 10 || inGameOptions)) {
                    effLo = (!inGameOptions && optExitFrames > 0) ? (1 << 1) : 0; // DS B cancels DS Options back to Select File
                    if (!inGameOptions && optExitFrames > 0) optExitFrames--;
                    effXy = 0;
                }
                stepCount++;
                int klo = 0x03ff & ~effLo;
                int kxy = 0x2c00 & ~effXy;
                nativeSetAnalog(analogLx, analogLy, analogRx);
                boolean dodgeFree = (curGs == 1 && curHudId <= 0 && !singleSwapped && !inGameOptions && shopViewMode == 0);
                nativeSetExtraBtns((dodgeFree && (physL2KeyDown || physL2AxisDown)) ? 1 : 0);
                int vblanks = nativeStepFrame(klo, kxy, touchX, touchY, touchDown, eng0Bmp, eng1Bmp);
                if (vblanks == 0) break;
                if (nativeConsumeOptionsRequest() != 0) {
                    inGameOptions = true;
                    optCursor = 0;
                }

                boolean okFe = nativeGetFrontendUi(feInts, feNames) != 0;
                hasFe = okFe;
                hasAllSlots = (okFe && feInts[0] == 3 && feInts[1] == 0)
                        && (nativeGetAllSlots(allSlotInts, allSlotNames) != 0);
                hasFieldMap = (nativeGetFieldMap(fmapHdr, fmapRooms) != 0);
                shopViewMode = (okFe && (feInts[0] == 1 || feInts[0] == 8)) ? nativeGetShopUi(shopBytes) : 0;
                hasSubmenu = (okFe && feInts[0] == 1 && (feInts[31] == 3 || feInts[31] == 4 || feInts[31] == 5
                        || feInts[31] == 6 || feInts[31] == 11 || feInts[31] == 12))
                        && (nativeGetSubmenuUi(subBytes) != 0);
                if (okFe && feInts[0] == 9 && feInts[1] == 0 && feInts[3] > 0) {
                    if (nativeCopyClassArtArgb(classArtBuf) != 0) {
                        classArtBmp.setPixels(classArtBuf, 0, DS_W, 0, 0, DS_W, 110);
                        hasClassArt = true;
                    }
                }
                if (okFe) {
                    int prevGs = curGs;
                    curGs = feInts[0];
                    curHudId = feInts[31];
                    if (curGs == 10 && prevGs != 10) {
                        optCursor = 0;
                        optExitFrames = 0;
                    }
                }
                if (fastSkipIntro && curGs == 14) {
                    nextNs = System.nanoTime();
                    continue;
                }
                if (singleScreen && !singleSwapped) {
                    nativeCopyEng1Alpha(eng1AlphaBmp);
                }

                drawFrame();
                fpsFrames++;
                nextNs = paceVBlank(nextNs, vblankNs);

                if (vblanks >= 2 && running) {
                    if (nativeCopyMidpoint(eng0Bmp, eng1Bmp) != 0) {
                        drawFrame();
                        fpsFrames++;
                    }
                    nextNs = paceVBlank(nextNs, vblankNs);
                    for (int extra = 2; extra < vblanks && running; extra++) {
                        nextNs = paceVBlank(nextNs, vblankNs);
                    }
                }
                long now = System.nanoTime();
                if (now - fpsT0 >= 500_000_000L) {
                    measuredFps = (fpsFrames * 1_000_000_000f) / (float) (now - fpsT0);
                    fpsFrames = 0;
                    fpsT0 = now;
                }
            }
        }
    }
}
