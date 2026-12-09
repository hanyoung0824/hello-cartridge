# 카트리지 공유 라이브러리. 빌드하면 엔진 빌드 폴더의 cartridges/hello/에 생김
metaverse_add_cartridge(hello_cartridge NAME hello SOURCES HelloCartridge.cpp CONFIG cartridge-config.jsonc)
target_link_libraries(hello_cartridge PRIVATE hello_protocol)
