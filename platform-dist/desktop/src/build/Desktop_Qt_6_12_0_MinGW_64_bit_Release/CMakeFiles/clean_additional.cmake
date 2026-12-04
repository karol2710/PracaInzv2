# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\appv3_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\appv3_autogen.dir\\ParseCache.txt"
  "appv3_autogen"
  )
endif()
