#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "xml::xml_framework_compiled" for configuration "Debug"
set_property(TARGET xml::xml_framework_compiled APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(xml::xml_framework_compiled PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_DEBUG "CXX"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/lib/libxml_framework_compiled.a"
  )

list(APPEND _cmake_import_check_targets xml::xml_framework_compiled )
list(APPEND _cmake_import_check_files_for_xml::xml_framework_compiled "${_IMPORT_PREFIX}/lib/libxml_framework_compiled.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
