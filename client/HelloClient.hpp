#pragma once

#include "HelloPackets.hpp"
#include "metaverse/protocol/EnginePackets.hpp"
#include "realtimenet/client/Client.hpp"

#include <deque>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

// hello 서버에 붙는 콘솔 클라이언트. 로그인 서버에서 게스트로 입장권을 받아 로그인하고, 닉네임이 없으면 첫 줄로 정함
// 그다음 줄부터는 말. 로그인 토큰(브라우저라면 쿠키)은 tokenPath 파일에 두고 다음 실행 때 같은 계정으로 들어옴
// 훅과 패킷 핸들러는 메인 스레드에서 실행. 콘솔 입력은 입력 스레드가 받아 두고 onUpdate()에서 처리
class HelloClient : public realtimenet::Client
{
public:
    // configPath가 비어 있으면 실행 파일 옆의 client-config.jsonc
    // loginHost, loginPort는 로그인 서버(metaverse-engine/login) 주소
    HelloClient(std::string configPath, std::filesystem::path tokenPath, std::string loginHost,
                unsigned short loginPort);

    ~HelloClient() override;

protected:
    void onUpdate() override;

    void onConnected() override;

    void onDisconnected(const realtimenet::DisconnectInfo &info) override;

    void onSessionResumed() override;

    void onSessionLost() override;

private:
    // 빈 줄이나 입력 끝에서 멈춤. 입력 끝은 빈 줄로 넘김
    void readInput();

    std::vector<std::string> takeInputLines();

    void handleInputLine(const std::string &line);

    void login();

    void handleLoginResult(const metaverse::s2c::LoginResult &packet);

    void handleSetNicknameResult(const metaverse::s2c::SetNicknameResult &packet);

    void handleSaid(const hello::s2c::Said &packet);

private:
    const std::filesystem::path m_tokenPath;
    const std::string m_loginHost;
    const unsigned short m_loginPort;
    bool m_loggedIn = false;
    // 정해진 닉네임. 비어 있으면 아직 입장 전
    std::string m_nickname;
    bool m_quitting = false;

    // 처음 접속한 뒤 시작. 첫 접속에 실패하면 입력을 기다리지 않고 끝내기 위함
    std::thread m_inputThread;
    std::mutex m_inputMutex;
    std::deque<std::string> m_inputLines;
};
