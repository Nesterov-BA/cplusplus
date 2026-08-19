#include <string>
#define CPPHTTPLIB_OPENSSL_SUPPORT 0
#include <httplib.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class AnkiClient {
private:
  std::string host;
  int port;

public:
  AnkiClient(std::string h = "127.0.0.1", int p = 8765) : host(h), port(p) {}

  // Core method to send actions to AnkiConnect
  json request(const std::string &action, const json &params = json::object()) {
    httplib::Client cli(host, port);

    // Optional: set a timeout (e.g., 5 seconds)
    cli.set_connection_timeout(30, 0); // 5 sec connect timeout
    cli.set_read_timeout(60, 0);       // 5 sec read timeout

    json body = {{"action", action}, {"version", 6}};
    if (!params.empty()) {
      body["params"] = params;
    }

    auto res = cli.Post("/", body.dump(), "application/json");

    if (!res) {
      // Detailed connection error
      auto err = res.error(); // httplib::Error enum
      std::cerr << "Connection error: " << httplib::to_string(err) << std::endl;
      throw std::runtime_error("Failed to connect to Anki. Is it running?");
    }

    if (res->status != 200) {
      std::cerr << "HTTP error: status " << res->status
                << ", body: " << res->body << std::endl;
      throw std::runtime_error("Anki returned non-200 status");
    }

    try {
      return json::parse(res->body);
    } catch (const json::parse_error &e) {
      std::cerr << "JSON parse error: " << e.what()
                << "\nRaw response: " << res->body << std::endl;
      throw;
    }
  }
};
