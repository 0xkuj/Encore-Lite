// iOS 16 terminates the process if the legacy EventKit request has no matching
// usage description. The new FullAccess and WriteOnly keys do not satisfy TCC.
#pragma once
#import <Foundation/Foundation.h>
#import <objc/message.h>

static void installEventKit(id (^usage)(NSString *)) {
    const char *names[] = {"requestFullAccessToEventsWithCompletion:", "requestWriteOnlyAccessToEventsWithCompletion:",
                           "requestFullAccessToRemindersWithCompletion:"};
    for (int i = 0; i < 3; i++) {
        NSUInteger type = i == 2 ? 1 : 0;       // EKEntityTypeEvent, EKEntityTypeReminder
        BOOL writeOnly = i == 1;
        add("EKEventStore", names[i], ^(id store, void (^done)(BOOL, NSError *)) {
            if (!done) return;
            // Never turn a write-only request into full read/write access.
            id purpose = writeOnly ? nil : usage(type ? @"NSRemindersUsageDescription" : @"NSCalendarsUsageDescription");
            if (![purpose isKindOfClass:NSString.class] ||
                ![purpose stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet].length) {
                dispatch_async(dispatch_get_main_queue(), ^{ done(NO, nil); });
                return;
            }
            ((void (*)(id, SEL, NSUInteger, id))objc_msgSend)(store, sel_registerName("requestAccessToEntityType:completion:"),
                                                              type, done);
        }, "v@:@?", NO);
    }
}
