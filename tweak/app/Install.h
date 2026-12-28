// Installs an IPA, downloaded or chosen by the user, and waits until encore-patch has made the app ready to open.
#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN
// What is in an IPA: "id", "name", "version" and "minimum", with "item", its number on the App Store, and "installed", the version of the
// app that it would replace, where there are any. nil, and why in `error`, if it cannot be installed. Reads a few hundred kilobytes of the file.
NSDictionary<NSString *, NSString *> *_Nullable EncoreReadIPA(NSString *ipa, NSString *_Nullable *_Nonnull error);
// `itemID` and `name` are the app's on the App Store, which recognizes installed apps by them. `state` is encore-patch's folder.
// `chosen`: the user picked this file, so the choice of downloads does not matter. The blocks are called on the main thread; `arrived` when
// iOS has installed the app, before it is patched. `error` is nil when the app can be opened. The IPA is deleted either way.
void EncoreInstallIPA(NSString *ipa, NSString *_Nullable itemID, NSString *_Nullable name, BOOL chosen, NSString *state,
                      void (^progress)(NSString *message), void (^_Nullable arrived)(NSString *identifier), void (^completion)(NSString *_Nullable error));
NS_ASSUME_NONNULL_END
