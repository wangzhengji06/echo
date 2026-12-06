#include <socket.hpp>

#include <print>

// Try it with: nc 127.0.0.1 5555
int main() {
  const FileDescriptor listener{make_listener(5555)};
  std::println("listening on port 5555");

  // TODO (step 4): accept a client, echo, and repeat forever
  echo(accept_client((listener)));
}
