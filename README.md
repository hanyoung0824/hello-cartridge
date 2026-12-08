# hello-cartridge

[metaverse-engine](https://github.com/hanyoung0824/metaverse-engine)에 끼우는 가장 작은 **카트리지** 예제입니다.
접속한 사람끼리 말을 주고받습니다. 접속, 로그인, 사용자 목록은 엔진이 맡고, 여기에는 말하기 규칙만 둡니다.

## 구조

```
CMakeLists.txt        엔진이 add_subdirectory()로 가져가는 진입점
protocol/             서버와 클라이언트가 함께 쓰는 패킷 정의 (Say, Said)
server/               카트리지 (metaverse::Cartridge 구현)와 서버 설정
client/               콘솔 클라이언트
```

## 빌드와 실행

두 저장소를 나란히 클론한 뒤, 엔진 쪽에서 이 폴더를 카트리지로 지정해 빌드합니다.

```
git clone --recursive https://github.com/hanyoung0824/metaverse-engine.git
git clone https://github.com/hanyoung0824/hello-cartridge.git
cd metaverse-engine
export VCPKG_ROOT=<vcpkg 설치 경로>
cmake --preset linux-debug -DMETAVERSE_CARTRIDGE=../hello-cartridge
cmake --build --preset linux-debug

cd build/linux-debug
./metaverse_server cartridges/hello/server-config.jsonc   # 포트 12345, WebSocket
./hello_client                                            # 터미널마다 하나씩 띄워 닉네임을 입력하고 말하기
```

카트리지를 만드는 규칙과 설정 파일 항목은 metaverse-engine README의 "카트리지 만들기", "설정 파일"을 봅니다.
