#pragma once

#include <QuickBase64SpecJSI.h>

#include <memory>
#include <string>

namespace facebook::react {

class QuickBase64Impl
  : public NativeQuickBase64CxxSpec<QuickBase64Impl> {
public:
  QuickBase64Impl(std::shared_ptr<CallInvoker> jsInvoker);

  std::string encode(jsi::Runtime& rt, std::string input);
  std::string decode(jsi::Runtime& rt, std::string input);
};

}
