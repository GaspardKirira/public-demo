#include <public-demo/public-demo.hpp>
#include <iostream>

int main()
{
  auto nodes = public-demo::make_chain(3);
  std::cout << "nodes=" << nodes.size() << "\n";
  return 0;
}
