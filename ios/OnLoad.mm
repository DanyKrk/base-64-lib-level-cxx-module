#import <Foundation/Foundation.h>
#import "QuickBase64MvpImpl.h"
#import <ReactCommon/CxxTurboModuleUtils.h>

@interface QuickBase64MvpOnLoad : NSObject
@end

@implementation QuickBase64MvpOnLoad

using namespace facebook::react;

+ (void)load
{
  registerCxxModuleToGlobalModuleMap(
    std::string(QuickBase64MvpImpl::kModuleName),
    [](std::shared_ptr<CallInvoker> jsInvoker) {
      return std::make_shared<QuickBase64MvpImpl>(jsInvoker);
    }
  );
}

@end
