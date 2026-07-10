#include <vix/tests/tests.hpp>
#include <public-demo/public-demo.hpp>

int main()
{
  using namespace vix::tests;

  auto &registry = TestRegistry::instance();
  registry.clear();

  registry.add(TestCase("public-demo basic test", [] {
    auto nodes = public-demo::make_chain(5);
    Assert::equal(nodes.size(), static_cast<std::size_t>(5));
  }));

  return TestRunner::run_all_and_exit();
}
