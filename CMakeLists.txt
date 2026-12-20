# C_STANDARD 17 gibt es erst ab CMake 3.21
cmake_minimum_required(VERSION 3.21)

project(obs-fsr1-filter VERSION 0.2.1 LANGUAGES C)

find_package(libobs REQUIRED)

add_library(${PROJECT_NAME} MODULE src/plugin.c)

target_link_libraries(${PROJECT_NAME} PRIVATE OBS::libobs)
if(NOT MSVC)
  target_link_libraries(${PROJECT_NAME} PRIVATE m)
endif()

set_target_properties(
  ${PROJECT_NAME}
  PROPERTIES PREFIX ""
             C_STANDARD 17
             C_STANDARD_REQUIRED ON
             C_VISIBILITY_PRESET hidden)

if(NOT MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

# Selbsttest ohne libobs: ctest
enable_testing()
add_executable(test_output_size tests/test_output_size.c)
target_include_directories(test_output_size PRIVATE src)
set_target_properties(test_output_size PROPERTIES C_STANDARD 17 C_STANDARD_REQUIRED ON)
if(NOT MSVC)
  target_compile_options(test_output_size PRIVATE -Wall -Wextra)
endif()
add_test(NAME output_size COMMAND test_output_size)

# Installationspfade im "klassischen" OBS-Layout, das auch die Flatpak-
# Erweiterungen (/app/plugins/<Name>/...) nutzen:
#   <prefix>/lib/obs-plugins/obs-fsr1-filter.so
#   <prefix>/share/obs/obs-plugins/obs-fsr1-filter/{effects,locale}
# Bei Bedarf überschreiben, z. B. -DOBS_PLUGIN_DESTINATION=lib/x86_64-linux-gnu/obs-plugins
set(OBS_PLUGIN_DESTINATION
    "lib/obs-plugins"
    CACHE STRING "Zielordner der Plugin-Bibliothek (relativ zum Prefix)")
set(OBS_DATA_DESTINATION
    "share/obs/obs-plugins/${PROJECT_NAME}"
    CACHE STRING "Zielordner der Plugin-Daten (relativ zum Prefix)")

install(TARGETS ${PROJECT_NAME} LIBRARY DESTINATION "${OBS_PLUGIN_DESTINATION}")
install(DIRECTORY data/ DESTINATION "${OBS_DATA_DESTINATION}")
# Lizenztexte mit ausliefern (MIT von AMD/NVIDIA, BSD-3-Clause von Qualcomm, LGPL-3.0 von RAVU
# und FSRCNNX verlangen das)
install(FILES LICENSE THIRD_PARTY_NOTICES.txt DESTINATION "${OBS_DATA_DESTINATION}")
install(DIRECTORY LICENSES DESTINATION "${OBS_DATA_DESTINATION}")
