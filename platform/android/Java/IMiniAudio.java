package ${YYAndroidPackageName};

import com.teammio.iminiaudio.IMiniAudioLifecycle;

public final class IMiniAudio extends IMiniAudioInternal {
    public IMiniAudio() { IMiniAudioLifecycle.install(RunnerActivity.CurrentActivity); }
    @Override public void onPause() { IMiniAudioLifecycle.onPause(); }
    @Override public void onResume() {
        IMiniAudioLifecycle.install(RunnerActivity.CurrentActivity);
        IMiniAudioLifecycle.onResume();
    }
    @Override public void onDestroy() { IMiniAudioLifecycle.onDestroy(); }
}
