package ${YYAndroidPackageName};
import static com.gamemaker.ExtensionCore.ExtBridge.IMiniAudioBridge.*;
import java.lang.String;
import java.nio.ByteBuffer;

public class IMiniAudioInternal extends RunnerSocial {
    public double __EXT_NATIVE__IMiniAudio_queue_buffer(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__IMiniAudio_queue_buffer(__arg_buffer, __arg_buffer_length);
    }
    public double __EXT_NATIVE__ima_native_call(ByteBuffer __arg_buffer, double __arg_buffer_length, ByteBuffer __ret_buffer, double __ret_buffer_length)
    {
        return __EXT_JNI__ima_native_call(__arg_buffer, __arg_buffer_length, __ret_buffer, __ret_buffer_length);
    }
    public double __EXT_NATIVE__ima_native_shutdown()
    {
        return __EXT_JNI__ima_native_shutdown();
    }
    public double __EXT_NATIVE__ima_native_copy(ByteBuffer __arg_buffer, double __arg_buffer_length)
    {
        return __EXT_JNI__ima_native_copy(__arg_buffer, __arg_buffer_length);
    }
}