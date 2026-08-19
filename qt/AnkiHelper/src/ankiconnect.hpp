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

    // Structure required by AnkiConnect API v6
    json body = {{"action", action}, {"version", 6}};

    if (!params.empty()) {
      body["params"] = params;
    }

    // Send POST request
    auto res = cli.Post("/", body.dump(), "application/json");

    if (res && res->status == 200) {
      return json::parse(res->body);
    } else {
      throw std::runtime_error("Failed to connect to Anki. Is it running?");
    }
  }
};
