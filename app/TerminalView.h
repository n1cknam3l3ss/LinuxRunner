//
//  TerminalView.h
//  iSH
//
//  Created by Theodore Dubois on 11/3/17.
//

#import <UIKit/UIKit.h>
#import "Terminal.h"

enum OverrideAppearance {
    OverrideAppearanceNone,
    OverrideAppearanceLight,
    OverrideAppearanceDark,
};

@interface TerminalView : UIView <UITextInput, WKScriptMessageHandler, UIScrollViewDelegate>

@property IBInspectable (nonatomic) BOOL canBecomeFirstResponder;

@property (nonatomic) CGFloat overrideFontSize;
@property (readonly) CGFloat effectiveFontSize;
@property (nonatomic) enum OverrideAppearance overrideAppearance;

@property (nonatomic) UIKeyboardAppearance keyboardAppearance;

@property (weak) IBOutlet UIInputView *inputAccessoryView;
@property (weak) IBOutlet UIButton *controlKey;
@property (weak, nullable) UIButton *altKey;   // latched Alt: next character is sent with an ESC prefix
@property (weak, nullable) UIButton *shiftKey; // latched Shift: modifies next character/key

@property (nonatomic) Terminal *terminal;

/// Bitmask (1=Shift, 2=Alt, 4=Ctrl) of currently active/latched bar modifiers, clearing non-held latches.
- (int)consumeModifierFlags;
/// Sends text verbatim (without newline->CR conversion or modifier latching).
- (void)sendRawText:(NSString *)text;
/// Sends text verbatim without forcing scrollToBottom (for PgUp/PgDn).
- (void)sendRawTextWithoutScroll:(NSString *)text;

@end
