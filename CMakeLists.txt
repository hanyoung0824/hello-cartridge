# 엔진에 끼우는 가장 작은 카트리지. 접속한 사람끼리 말을 주고받음
# 단독으로 빌드하지 않고 metaverse-engine이 함께 빌드함
#   cd ../metaverse-engine && cmake --preset linux-debug -DMETAVERSE_CARTRIDGE=../hello-cartridge

# 서버와 클라이언트가 함께 쓰는 패킷 정의
# 패킷 읽기, 쓰기 코드는 카트리지는 엔진 라이브러리에서, 클라이언트는 realtime-net에서 가져가므로 헤더만 넘김
add_library(hello_protocol INTERFACE protocol/HelloPackets.hpp)
target_include_directories(hello_protocol INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/protocol)
target_link_libraries(hello_protocol INTERFACE $<COMPILE_ONLY:metaverse::protocol>)

add_subdirectory(server)
add_subdirectory(client)
