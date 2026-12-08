// 사용법: hello_client [--config <client-config.jsonc>] [--profile <이름>]
//   --config   기본값: 실행 파일 옆의 client-config.jsonc
//   --profile  게스트 토큰을 현재 폴더의 hello-<이름>.token에 둠. 기본값 default
//              같은 계정은 한 번에 한 곳에서만 접속하므로 터미널마다 다른 이름을 씀

#include "HelloClient.hpp"

#include <iostream>
#include <string>
#include <string_view>

int main(int argc, char *argv[])
{
    std::string config;
    std::string profile = "default";

    if (argc % 2 == 0)
    {
        std::cerr << "usage: hello_client [--config <client-config.jsonc>] [--profile <name>]\n";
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
        else
        {
            std::cerr << "unknown option " << option << '\n';
            return 2;
        }
    }

    HelloClient client(config, "hello-" + profile + ".token");
    const int result = client.run();

    if (result == 0)
    {
        std::cout << "Disconnected\n";
    }

    return result;
}
