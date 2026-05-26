#pragma once

#include <QuickBase64MvpSpecJSI.h>

#include <memory>

namespace facebook::react {

class QuickBase64MvpImpl
  : public NativeQuickBase64MvpCxxSpec<QuickBase64MvpImpl> {
public:
  QuickBase64MvpImpl(std::shared_ptr<CallInvoker> jsInvoker);

  double multiply(jsi::Runtime& rt, double a, double b);
};

}
