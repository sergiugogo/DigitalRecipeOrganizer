# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\DigitalRecipeOrganizerTests_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\DigitalRecipeOrganizerTests_autogen.dir\\ParseCache.txt"
  "CMakeFiles\\DigitalRecipeOrganizer_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\DigitalRecipeOrganizer_autogen.dir\\ParseCache.txt"
  "DigitalRecipeOrganizerTests_autogen"
  "DigitalRecipeOrganizer_autogen"
  )
endif()
