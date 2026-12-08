#include "LoginApi.hpp"

#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <nlohmann/json.hpp>

#include <fstream>

namespace
{
    namespace beast = boost::beast;
    namespace http = beast::http;

    constexpr std::string_view cookieName = "metaverse_login=";

    struct Reply
    {
        int status = 0;
        nlohmann::json body;
        std::string token; // Set-Cookie로 받은 로그인 토큰
    };

    Reply post(const std::string &host, unsigned short port, const std::string &path, const std::string &token)
    {
        boost::asio::io_context io;
        beast::tcp_stream stream(io);
        boost::asio::ip::tcp::resolver resolver(io);
        stream.expires_after(std::chrono::seconds(10));
        stream.connect(resolver.resolve(host, std::to_string(port)));

        http::request<http::string_body> request(http::verb::post, path, 11);
        request.set(http::field::host, host);
        request.set(http::field::content_type, "application/json");
        request.body() = "{}";

        if (!token.empty())
        {
            request.set(http::field::cookie, std::string(cookieName) + token);
        }

        request.prepare_payload();
        http::write(stream, request);

        beast::flat_buffer buffer;
        http::response<http::string_body> response;
        http::read(stream, buffer, response);

        Reply reply;
        reply.status = static_cast<int>(response.result_int());
        reply.body = nlohmann::json::parse(response.body(), nullptr, false);
        const std::string setCookie(response[http::field::set_cookie]);

        if (setCookie.starts_with(cookieName))
        {
            reply.token = setCookie.substr(cookieName.size(), setCookie.find(';') - cookieName.size());
        }

        return reply;
    }
} // namespace

std::optional<std::string> fetchTicket(const std::string &host, unsigned short port,
                                       const std::filesystem::path &cookiePath, std::string &error)
{
    try
    {
        std::string token;
        std::ifstream(cookiePath) >> token;

        if (!token.empty())
        {
            const Reply ticket = post(host, port, "/auth/ticket", token);

            if (ticket.status == 200)
            {
                return ticket.body.value("ticket", "");
            }

            if (ticket.status != 401)
            {
                error = "ticket request failed with HTTP " + std::to_string(ticket.status);
                return std::nullopt;
            }

            // 로그인 서버가 모르는 토큰(DB를 비웠거나 다른 서버). 새 게스트로 시작함
            std::filesystem::remove(cookiePath);
        }

        const Reply guest = post(host, port, "/auth/guest", "");

        if (guest.status != 200 || guest.token.empty())
        {
            error = "guest login failed with HTTP " + std::to_string(guest.status);
            return std::nullopt;
        }

        std::ofstream(cookiePath) << guest.token << '\n';
        const Reply ticket = post(host, port, "/auth/ticket", guest.token);

        if (ticket.status != 200)
        {
            error = "ticket request failed with HTTP " + std::to_string(ticket.status);
            return std::nullopt;
        }

        return ticket.body.value("ticket", "");
    }
    catch (const std::exception &e)
    {
        error = e.what();
        return std::nullopt;
    }
}
