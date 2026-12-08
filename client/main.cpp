// 사용법: hello_client [--config <client-config.jsonc>] [--profile <이름>] [--login <주소:포트>]
//   --config   기본값: 실행 파일 옆의 client-config.jsonc
//   --login    로그인 서버(metaverse-engine/login). 기본값 127.0.0.1:8080
//   --profile  로그인 토큰을 현재 폴더의 hello-<이름>.token에 둠. 기본값 default
//              같은 계정은 한 번에 한 곳에서만 접속하므로 터미널마다 다른 이름을 씀

#include "HelloClient.hpp"

#include <iostream>
#include <string>
#include <string_view>

int main(int argc, char *argv[])
{
    std::string config;
    std::string profile = "default";
    std::string loginHost = "127.0.0.1";
    unsigned short loginPort = 8080;

    if (argc % 2 == 0)
    {
        std::cerr << "usage: hello_client [--config <client-config.jsonc>] [--profile <name>] [--login <host:port>]\n";
        return 2;
    }

    for (int i = 1; i + 1 < argc; i += 2)
    {
        const std::string_view option = argv[i];

        if (option == "--config")
        {
            config = argv[i + 1];
        }
        else if (option == "--profile")
        {
            profile = argv[i + 1];
        }
        else if (option == "--login")
        {
            const std::string_view value = argv[i + 1];
            const std::size_t colon = value.rfind(':');
            loginHost = std::string(value.substr(0, colon));

            if (colon != std::string_view::npos)
            {
                loginPort = static_cast<unsigned short>(std::stoi(std::string(value.substr(colon + 1))));
            }
        }
        else
        {
            std::cerr << "unknown option " << option << '\n';
            return 2;
        }
    }

    HelloClient client(config, "hello-" + profile + ".token", loginHost, loginPort);
    const int result = client.run();

    if (result == 0)
    {
        std::cout << "Disconnected\n";
    }

    return result;
}
