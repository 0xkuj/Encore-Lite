#pragma once
// Only for the separate iOS 17+ build. No new framework classes are required.
#import <UIKit/UIKit.h>
#include "Traits.h"

static BOOL tabHidden(UITabBarController *tabs, SEL cmd) {
    return tabs.tabBar.hidden;
}

static void hideTab(UITabBarController *tabs, SEL cmd, BOOL hidden) {
    tabs.tabBar.hidden = hidden;
    [tabs.viewIfLoaded setNeedsLayout];
}

static void hideTabAnimated(UITabBarController *tabs, SEL cmd, BOOL hidden, BOOL animated) {
    if (animated && tabs.tabBar.window && !UIAccessibilityIsReduceMotionEnabled()) {
        [UIView transitionWithView:tabs.tabBar duration:0.2 options:UIViewAnimationOptionTransitionCrossDissolve
                        animations:^{ hideTab(tabs, cmd, hidden); } completion:nil];
    } else {
        hideTab(tabs, cmd, hidden);
    }
}

static id fixedSpace(Class cls, SEL cmd) {
    return [[[cls alloc] initWithBarButtonSystemItem:UIBarButtonSystemItemFixedSpace target:nil action:nil] autorelease];
}

static id glassButton(Class cls, SEL cmd) {
    UIButtonConfiguration *config = [cls grayButtonConfiguration];
    config.cornerStyle = UIButtonConfigurationCornerStyleCapsule;
    return config;
}

static id prominentButton(Class cls, SEL cmd) {
    UIButtonConfiguration *config = [cls filledButtonConfiguration];
    config.cornerStyle = UIButtonConfigurationCornerStyleCapsule;
    return config;
}

static void batchTabs(UITabBarController *tabs, SEL cmd, void (^updates)(void)) {
    // Older controllers commit each change immediately. Preserve the final layout.
    updates();
    [tabs.viewIfLoaded setNeedsLayout];
}

static void install_modern_controls(void) {
    Class tabs = objc_getClass("UITabBarController");
    add_missing(tabs, "isTabBarHidden", (IMP)tabHidden, "B@:");
    add_missing(tabs, "setTabBarHidden:", (IMP)hideTab, "v@:B");
    add_missing(tabs, "setTabBarHidden:animated:", (IMP)hideTabAnimated, "v@:BB");
    add_missing(tabs, "performBatchUpdates:", (IMP)batchTabs, "v@:@?");
    add_missing(objc_getMetaClass("UIBarButtonItem"), "fixedSpaceItem", (IMP)fixedSpace, "@@:");
    Class buttons = objc_getMetaClass("UIButtonConfiguration");
    add_missing(buttons, "glassButtonConfiguration", (IMP)glassButton, "@@:");
    add_missing(buttons, "clearGlassButtonConfiguration", (IMP)glassButton, "@@:");
    add_missing(buttons, "prominentGlassButtonConfiguration", (IMP)prominentButton, "@@:");
    add_missing(buttons, "prominentClearGlassButtonConfiguration", (IMP)prominentButton, "@@:");
}
