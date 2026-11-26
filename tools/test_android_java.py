"""Compile Java lifecycle against android.jar and the actual RunnerSocial source.
Only the generated transport/Activity are stubs here; APK/Runner validation is separate.
"""
import argparse,re,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
    p=argparse.ArgumentParser();p.add_argument('--javac',default=r'D:\Program Files\Java\jdk\25\bin\javac.exe');p.add_argument('--android-jar',default=r'D:\Android\Sdk\platforms\android-35\android.jar');p.add_argument('--runtime',default=r'C:\Users\User\AppData\Local\GameMakerCLI\cache\runtimes-gms2\runtime-2026.0.0.23');a=p.parse_args()
    out=ROOT/'.artifacts/java-test';src=out/'src/com/test/iminiaudio';src.mkdir(parents=True,exist_ok=True)
    runner=Path(a.runtime)/'android/runner/ProjectFiles/src/main/java/YYAndroidPackageDomain/YYAndroidPackageCompany/YYAndroidPackageProduct/RunnerSocial.java'
    social=runner.read_text();social=re.sub(r'^package .*?;', 'package com.test.iminiaudio;',social,count=1,flags=re.M)
    (src/'RunnerSocial.java').write_text(social)
    for filename in ('ISocial.java','IExtensionBase.java'):
        contract=runner.with_name(filename).read_text();contract=re.sub(r'^package .*?;', 'package com.test.iminiaudio;',contract,count=1,flags=re.M)
        (src/filename).write_text(contract)
    (src/'IMiniAudioInternal.java').write_text('package com.test.iminiaudio; public class IMiniAudioInternal extends RunnerSocial {}')
    (src/'RunnerActivity.java').write_text('package com.test.iminiaudio; public class RunnerActivity { public static android.app.Activity CurrentActivity; }')
    (src/'IMiniAudio.java').write_text((ROOT/'platform/android/Java/IMiniAudio.java').read_text().replace('${YYAndroidPackageName}','com.test.iminiaudio'))
    sources=list(src.glob('*.java'))+[ROOT/'platform/android/Java/com/teammio/iminiaudio/IMiniAudioLifecycle.java']
    subprocess.run([a.javac,'-J-Duser.language=en','-encoding','UTF-8','-Xlint:-options','--release','8','-classpath',a.android_jar,'-d',str(out/'classes')]+[str(x) for x in sources],check=True)
    print('Android lifecycle Java compile: PASS (transport and Activity stubs; actual RunnerSocial)')
if __name__=='__main__':main()
