// Stand-in for <jni.h>, so that the test compiles without a JDK or the NDK. Arrays have length 0 and the array and
// string functions return null.
#ifndef RS_FAKE_JNI_H
#define RS_FAKE_JNI_H
#include <cstdint>

typedef int32_t jint;
typedef int64_t jlong;
typedef int8_t jbyte;
typedef uint8_t jboolean;
typedef jint jsize;
// The class names of the real C++ <jni.h> (inout.hpp declares _jbyteArray and _jintArray itself).
class _jobject {};
class _jclass : public _jobject {};
class _jstring : public _jobject {};
class _jarray : public _jobject {};
class _jobjectArray : public _jarray {};
class _jbyteArray : public _jarray {};
class _jlongArray : public _jarray {};
class _jintArray : public _jarray {};
typedef _jobject *jobject;
typedef _jclass *jclass;
typedef _jstring *jstring;
typedef _jarray *jarray;
typedef _jobjectArray *jobjectArray;
typedef _jbyteArray *jbyteArray;
typedef _jlongArray *jlongArray;
typedef _jintArray *jintArray;

#define JNIEXPORT
#define JNICALL

struct JNIEnv {
    jsize GetArrayLength(jarray) { return 0; }
    jlongArray NewLongArray(jsize) { return nullptr; }
    void SetLongArrayRegion(jlongArray, jsize, jsize, const jlong *) {}
    void GetLongArrayRegion(jlongArray, jsize, jsize, jlong *) {}
    jintArray NewIntArray(jsize) { return nullptr; }
    void SetIntArrayRegion(jintArray, jsize, jsize, const jint *) {}
    void GetIntArrayRegion(jintArray, jsize, jsize, jint *) {}
    jbyteArray NewByteArray(jsize) { return nullptr; }
    void SetByteArrayRegion(jbyteArray, jsize, jsize, const jbyte *) {}
    void GetByteArrayRegion(jbyteArray, jsize, jsize, jbyte *) {}
    void SetObjectArrayElement(jobjectArray, jsize, jobject) {}
    void DeleteLocalRef(jobject) {}
    jstring NewStringUTF(const char *) { return nullptr; }
    jobject GetObjectArrayElement(jobjectArray, jsize) { return nullptr; }
    jsize GetStringUTFLength(jstring) { return 0; }
    jsize GetStringLength(jstring) { return 0; }
    void GetStringUTFRegion(jstring, jsize, jsize, char *) {}
};
#endif
