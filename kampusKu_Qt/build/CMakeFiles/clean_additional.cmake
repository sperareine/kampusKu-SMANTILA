# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "CMakeFiles/kampusku_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/kampusku_autogen.dir/ParseCache.txt"
  "kampusku_autogen"
  )
endif()
