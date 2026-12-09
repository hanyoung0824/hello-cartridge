# hello-cartridge

[metaverse-engine](https://github.com/hanyoung0824/metaverse-engine)에 끼우는 가장 작은 **카트리지** 예제입니다.
접속한 사람끼리 말을 주고받습니다. 접속, 로그인, 사용자 목록은 엔진이 맡고, 여기에는 말하기 규칙만 둡니다.

## 구조

```
CMakeLists.txt        엔진이 add_subdirectory()로 가져가는 진입점
protocol/             서버와 클라이언트가 함께 쓰는 패킷 정의 (Say, Said)
server/               카트리지 (metaverse::Cartridge 구현)와 카트리지 설정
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

docker compose up -d                                      # 개발용 DB. 계정이 DB에 있음
cd build/linux-debug
(cd ~/projects/metaverse-engine/login && npm start &)    # 로그인 서버, 127.0.0.1:8080
./metaverse_server                                        # 엔진 기본 설정이 hello를 띄움. 포트 12345, WebSocket
./hello_client --profile a                                # 터미널마다 다른 --profile로 띄워 말하기
```

`hello_client`는 로그인 서버(metaverse-engine의 `login/`)에서 게스트로 로그인해 입장권을 받아 게임 서버에 들어갑니다. 브라우저라면 쿠키에 둘 로그인 토큰을 현재 폴더의 `hello-<profile>.token`에 둡니다.
다음 실행 때 같은 계정으로 들어오고, 처음이면 닉네임을 물어봅니다. 로그인 서버 주소는 `--login 127.0.0.1:8080`으로 바꿉니다.

서버 설정(네트워크, 계정 DB, 어떤 카트리지를 띄울지)은 엔진의 `server/server-config.jsonc`에 있고, 이 저장소에는 카트리지 설정(`server/cartridge-config.jsonc`)만 둡니다.
카트리지를 만드는 규칙과 설정 파일 항목은 metaverse-engine README의 "카트리지 만들기", "설정 파일"을 봅니다.
