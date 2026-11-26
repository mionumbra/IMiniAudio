#pragma once
namespace ima {
#ifdef __ANDROID__
int android_recording_permission(bool request);
#else
inline int android_recording_permission(bool) { return -1; }
#endif
}
