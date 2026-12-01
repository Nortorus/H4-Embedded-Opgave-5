# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  [[C:\Embedded\Opgave-5\out\SSD1306Display\default.cmf]]
  [[C:\Embedded\Opgave-5\out\SSD1306Display\default.hex]]
  [[C:\Embedded\Opgave-5\out\SSD1306Display\default.hxl]]
  [[C:\Embedded\Opgave-5\out\SSD1306Display\default.mum]]
  [[C:\Embedded\Opgave-5\out\SSD1306Display\default.o]]
  [[C:\Embedded\Opgave-5\out\SSD1306Display\default.sdb]]
  [[C:\Embedded\Opgave-5\out\SSD1306Display\default.sym]]
  )
endif()
