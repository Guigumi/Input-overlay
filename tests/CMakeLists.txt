set(TEST_SUPPORT_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/test_stubs.c)

function(add_obs_unit_test TEST_NAME)
  add_executable(${TEST_NAME} ${ARGN})
  target_include_directories(${TEST_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src)
  target_link_libraries(${TEST_NAME} PRIVATE OBS::libobs)
  if(WIN32)
    target_link_libraries(${TEST_NAME} PRIVATE user32 gdi32)
  else()
    target_link_libraries(${TEST_NAME} PRIVATE m)
  endif()
  if(MSVC)
    target_compile_options(${TEST_NAME} PRIVATE /Gy)
    target_link_options(${TEST_NAME} PRIVATE /OPT:REF)
  else()
    target_compile_options(${TEST_NAME} PRIVATE -ffunction-sections -fdata-sections)
    target_link_options(${TEST_NAME} PRIVATE -Wl,--gc-sections)
  endif()
  add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
  if(WIN32)
    set_tests_properties(${TEST_NAME} PROPERTIES ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:${OBS_TEST_BIN_DIR}")
  endif()
endfunction()

add_obs_unit_test(test_keyboard_layout
  test_keyboard_layout.c
  ${CMAKE_SOURCE_DIR}/src/keyboard-overlay-layout.c
)
add_obs_unit_test(test_keyboard_keys
  test_keyboard_keys.c
  ${CMAKE_SOURCE_DIR}/src/keyboard-overlay-keys.c
  ${TEST_SUPPORT_SOURCES}
)
add_obs_unit_test(test_mouse_trail
  test_mouse_trail.c
  ${CMAKE_SOURCE_DIR}/src/mouse-overlay-trail.c
  ${CMAKE_SOURCE_DIR}/src/mouse-overlay-cursor.c
  ${TEST_SUPPORT_SOURCES}
)
add_obs_unit_test(test_mouse_click
  test_mouse_click.c
  ${CMAKE_SOURCE_DIR}/src/mouse-overlay-click.c
  ${CMAKE_SOURCE_DIR}/src/mouse-overlay-cursor.c
  ${TEST_SUPPORT_SOURCES}
)
add_obs_unit_test(test_mouse_cursor
  test_mouse_cursor.c
  ${CMAKE_SOURCE_DIR}/src/mouse-overlay-cursor.c
  ${TEST_SUPPORT_SOURCES}
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  add_executable(test_keyboard_evdev_map
    test_keyboard_evdev_map.c
    ${CMAKE_SOURCE_DIR}/src/keyboard-evdev-map.c
  )
  target_include_directories(test_keyboard_evdev_map PRIVATE ${CMAKE_SOURCE_DIR}/src)
  add_test(NAME test_keyboard_evdev_map COMMAND test_keyboard_evdev_map)

  add_executable(test_linux_capture_state
    test_linux_capture_state.c
    ${CMAKE_SOURCE_DIR}/src/keyboard-capture-linux-state.c
    ${CMAKE_SOURCE_DIR}/src/keyboard-evdev-map.c
    ${CMAKE_SOURCE_DIR}/src/mouse-capture-linux-state.c
  )
  target_include_directories(test_linux_capture_state PRIVATE ${CMAKE_SOURCE_DIR}/src)
  target_link_libraries(test_linux_capture_state PRIVATE Threads::Threads)
  add_test(NAME test_linux_capture_state COMMAND test_linux_capture_state)

  add_executable(test_evdev_core_linux
    test_evdev_core_linux.c
    ${CMAKE_SOURCE_DIR}/src/evdev-core-linux.c
  )
  target_include_directories(test_evdev_core_linux PRIVATE ${CMAKE_SOURCE_DIR}/src)
  target_link_libraries(test_evdev_core_linux PRIVATE Threads::Threads)
  add_test(NAME test_evdev_core_linux COMMAND test_evdev_core_linux)

  add_executable(test_linux_capture_integration
    test_linux_capture_integration.c
    ${CMAKE_SOURCE_DIR}/src/keyboard-capture-linux.c
    ${CMAKE_SOURCE_DIR}/src/keyboard-capture-linux-state.c
    ${CMAKE_SOURCE_DIR}/src/keyboard-evdev-map.c
    ${CMAKE_SOURCE_DIR}/src/mouse-capture-linux.c
    ${CMAKE_SOURCE_DIR}/src/mouse-capture-linux-x11.c
    ${CMAKE_SOURCE_DIR}/src/mouse-capture-linux-state.c
  )
  target_include_directories(test_linux_capture_integration PRIVATE ${CMAKE_SOURCE_DIR}/src)
  target_link_libraries(test_linux_capture_integration PRIVATE Threads::Threads PkgConfig::XCB)
  add_test(NAME test_linux_capture_integration COMMAND test_linux_capture_integration)

  add_executable(test_mouse_capture_linux_x11
    test_mouse_capture_linux_x11.c
    ${CMAKE_SOURCE_DIR}/src/mouse-capture-linux-x11.c
  )
  target_include_directories(test_mouse_capture_linux_x11 PRIVATE ${CMAKE_SOURCE_DIR}/src)
  target_link_libraries(test_mouse_capture_linux_x11 PRIVATE Threads::Threads PkgConfig::XCB)
  add_test(NAME test_mouse_capture_linux_x11 COMMAND test_mouse_capture_linux_x11)
endif()
