#import <AppKit/AppKit.h>
#import <MetalKit/MTKView.h>

@interface AppDelegate : NSObject <NSApplicationDelegate>
@end

@implementation AppDelegate {
  id<MTLDevice> device;
  NSWindow* window;
  NSView* view;
}

- (void)applicationDidFinishLaunching:(NSNotification*)notification {
  auto* ns_app = (NSApplication*)notification.object;
  [ns_app setActivationPolicy:NSApplicationActivationPolicyRegular];
  [ns_app activateIgnoringOtherApps:YES];

  // create metal device
  device = MTLCreateSystemDefaultDevice();

  // create window
  window = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 1280, 720)
                                       styleMask:NSWindowStyleMaskTitled |
                                                 NSWindowStyleMaskClosable |
                                                 NSWindowStyleMaskResizable
                                         backing:NSBackingStoreBuffered
                                           defer:NO];
  [window setMinSize:NSMakeSize(100, 100)];
  [window setTitle:@"3d-design-app"];
  [window center];

  // create view
  view = [[NSView alloc] initWithFrame:window.contentView.frame];
  [window setContentView:view];
  [window makeFirstResponder:view];

  // present window
  [window makeKeyAndOrderFront:nil];
}

- (void)applicationWillTerminate:(NSNotification*)notification {
}

- (bool)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)sender {
  return YES;
}

@end

int main() {
  NSApplication* ns_app = [NSApplication sharedApplication];
  AppDelegate* app_delegate = [[AppDelegate alloc] init];
  [ns_app setDelegate:app_delegate];
  [ns_app run];
  return 0;
}