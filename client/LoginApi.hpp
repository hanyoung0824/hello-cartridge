#pragma once

#include <filesystem>
#include <optional>
#include <string>

// 로그인 서버(metaverse-engine/login)에서 게임 서버 입장권을 받아 옴. 브라우저가 쿠키로 하는 일을 파일로 대신함
// cookiePath에 로그인 토큰이 있으면 그 계정의 입장권을, 없으면 새 게스트를 만든 뒤 입장권을 받음
// 부른 스레드를 막음. 실패하면 이유를 error에 담고 nullopt
std::optional<std::string> fetchTicket(const std::string &host, unsigned short port,
                                       const std::filesystem::path &cookiePath, std::string &error);
