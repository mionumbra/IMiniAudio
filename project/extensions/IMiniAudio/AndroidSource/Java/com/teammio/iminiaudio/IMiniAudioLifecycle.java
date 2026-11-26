package com.teammio.iminiaudio;

import android.Manifest;
import android.app.Activity;
import android.content.Context;
import android.content.pm.PackageManager;
import android.media.AudioAttributes;
import android.media.AudioFocusRequest;
import android.media.AudioManager;
import android.os.Handler;
import android.os.Looper;
import java.lang.ref.WeakReference;

/** Android API 26+: lifecycle signals go straight to native control, never through GML. */
public final class IMiniAudioLifecycle implements AudioManager.OnAudioFocusChangeListener {
    private static volatile IMiniAudioLifecycle instance;
    private final WeakReference<Activity> activity;
    private final AudioManager audio;
    private final AudioFocusRequest focus;
    private boolean paused = true;
    private boolean focusLost = true;
    private boolean ducked;
    private static final int RECORD_REQUEST = 0x494d;
    static { System.loadLibrary("IMiniAudio"); }
    private static native void nativeInstall();
    private static native void nativeState(int flags);
    private static native void nativeShutdown();

    private IMiniAudioLifecycle(Activity owner) {
        activity = new WeakReference<>(owner);
        audio = (AudioManager) owner.getApplicationContext().getSystemService(Context.AUDIO_SERVICE);
        focus = new AudioFocusRequest.Builder(AudioManager.AUDIOFOCUS_GAIN)
            .setAudioAttributes(new AudioAttributes.Builder()
                .setUsage(AudioAttributes.USAGE_GAME)
                .setContentType(AudioAttributes.CONTENT_TYPE_MUSIC).build())
            .setOnAudioFocusChangeListener(this, new Handler(Looper.getMainLooper()))
            .build();
        nativeInstall();
        publish();
    }
    public static synchronized void install(Activity owner) {
        if (owner != null && (instance == null || instance.activity.get() != owner)) {
            if (instance != null) instance.pause();
            instance = new IMiniAudioLifecycle(owner);
        }
    }
    private void publish() { nativeState((paused ? 1 : 0) | (focusLost ? 2 : 0) | (ducked ? 4 : 0)); }
    private synchronized void pause() {
        paused = true;
        publish();
        if (audio != null) audio.abandonAudioFocusRequest(focus);
    }
    private synchronized void resume() {
        paused = false;
        ducked = false;
        focusLost = audio == null || audio.requestAudioFocus(focus) != AudioManager.AUDIOFOCUS_REQUEST_GRANTED;
        publish();
    }
    @Override public synchronized void onAudioFocusChange(int change) {
        if (change == AudioManager.AUDIOFOCUS_GAIN) { focusLost = false; ducked = false; }
        else if (change == AudioManager.AUDIOFOCUS_LOSS_TRANSIENT_CAN_DUCK) { focusLost = false; ducked = true; }
        else { focusLost = true; ducked = false; }
        publish();
    }
    public static synchronized void onPause() { if (instance != null) instance.pause(); }
    public static synchronized void onResume() { if (instance != null) instance.resume(); }
    public static synchronized void onDestroy() {
        if (instance != null) { instance.pause(); instance = null; }
        nativeShutdown();
    }
    /** 1 granted, 0 not granted, -1 no Activity. Poll after a request. */
    public static int recordingPermission() {
        IMiniAudioLifecycle controller = instance;
        Activity owner = controller == null ? null : controller.activity.get();
        if (owner == null) return -1;
        return owner.checkSelfPermission(Manifest.permission.RECORD_AUDIO) == PackageManager.PERMISSION_GRANTED ? 1 : 0;
    }
    /** 1 already granted, 2 request queued, -1 unavailable. */
    public static int requestRecordingPermission() {
        if (recordingPermission() == 1) return 1;
        final IMiniAudioLifecycle controller = instance;
        Activity owner = controller == null ? null : controller.activity.get();
        if (owner == null) return -1;
        owner.runOnUiThread(() -> {
            if (!owner.isFinishing() && !owner.isDestroyed())
                owner.requestPermissions(new String[] { Manifest.permission.RECORD_AUDIO }, RECORD_REQUEST);
        });
        return 2;
    }
}
