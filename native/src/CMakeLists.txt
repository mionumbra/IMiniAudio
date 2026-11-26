set(IMA_ROOT "${CMAKE_CURRENT_LIST_DIR}/../..")
target_sources(${PROJECT_NAME} PRIVATE
 "${CMAKE_CURRENT_LIST_DIR}/native/IMiniAudio_native.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/miniaudio_impl.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/runtime.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/dispatch.generated.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/manual.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/storage.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/advanced.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/logging.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/lifecycle.cpp"
 "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/control.generated.cpp")
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_LIST_DIR}" "${IMA_ROOT}/third_party/miniaudio" "${IMA_ROOT}/third_party/stb_vorbis")
if(WIN32)
 target_link_libraries(${PROJECT_NAME} PRIVATE ole32 uuid winmm avrt)
elseif(ANDROID)
 target_sources(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_LIST_DIR}/iminiaudio/android.cpp")
 target_link_libraries(${PROJECT_NAME} PRIVATE log android dl)
endif()
