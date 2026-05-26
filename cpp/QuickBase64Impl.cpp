#include "QuickBase64MvpImpl.h"

namespace facebook::react {

QuickBase64MvpImpl::QuickBase64MvpImpl(
  std::shared_ptr<CallInvoker> jsInvoker
)
  : NativeQuickBase64MvpCxxSpec(std::move(jsInvoker)) {}

double QuickBase64MvpImpl::multiply(
  jsi::Runtime& rt,
  double a,
  double b
) {
  return a * b;
}

}
