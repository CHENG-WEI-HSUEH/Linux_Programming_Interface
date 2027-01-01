#include <iostream>

#include "universal_io/universal_io.hpp"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "Usage: " << argv[0] << " <source> <destination>\n";
    return 1;
  }

  const SysResult<std::size_t> res = CopyFile(argv[1], argv[2]);
  if (!res) {
    std::cerr << "Copy failed after " << res.value
              << " bytes: " << res.error.message() << '\n';
    return 1;
  }

  std::cout << "Copied " << res.value << " bytes from " << argv[1]
            << " to " << argv[2] << '\n';
  return 0;
}