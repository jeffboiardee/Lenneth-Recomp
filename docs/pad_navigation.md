# Keyboard and controller navigation for touch-only menus

Status (2026-12-19, branch `padnav`): first version working. Arrows, Tab / Shift+Tab and Return move between and
press the title and Options buttons (title -> Options -> Settings tested headless); the focused button plays its press
animation; touch input is unchanged (all title-menu tap paths give identical frames). Set `VALKYRIE_NAV_TRACE=1` to log
the buttons and the focus on each navigation key.

Still to do: check the particle effect on confirm against the recording; sliders and toggles in Settings (left/right
should adjust them); scroll lists; long-tap suppression while focused; key repeat for held arrows and the stick;
limiting navigation to menu screens (field and battle use the pad).

## Goal

Every touchable element in the game's menus can be reached and pressed with arrow keys, a d-pad or the left
analog stick, without a mouse or touch:

- **Focus:** the focused element plays its press (shrink) animation, without the particle effect.
- **Confirm** (Enter / A / cross): the element plays its particle effect and does what a tap does.
- **Blur** (focus moves away): the element scales back to its normal size.
- **Movement:** up/down/left/right move focus to the nearest touchable element in that direction. Tab and
  Shift+Tab (or shoulder buttons) step forward and backward through them in screen order.
- **Back** (Escape / B / circle) keeps its current meaning (the game's back key).

The Android release recorded on 2026-11-18 (`Screen Recording 2026-11-18 at 1.10.42 PM.mov`) is the visual
reference for the press and particle animations.

## How the game's buttons work

Menu buttons are SpriteStudio animation instances, `CSprSSBP::StInfoSSAE` (one per button).

| Offset | Meaning |
|---|---|
| `+0x05` | touch is bound (`BindTouch`) |
| `+0x06` | button is active |
| `+0x0c` | released this frame (`IsRelease`) |
| `+0x0d`, `+0x10` | pressed state |
| `+0x0e` | touching (`IsTouch`) |
| `+0x0f` | long tap (`IsLongTap`), e.g. "tap and hold for details" |
| `+0x18` | touch index that pressed the button |
| `+0x1c`, `+0x20`, `+0x28` | automatic button animation: enabled, animation id, flag (`SetAutoButtonAnime`) |
| `+0x70..+0x88` | touch rectangle: x, y, width, height (`BindTouch`) |

Every frame, `StInfoSSAE::Action` (0x2e4924) does the following:

1. Calls `isHit(self, &touchIndex, &x, &y)` (0x2e7dcc) to find the touch inside its rectangle.
2. Asks `CCursor::IsRelease(self+0x18)`, `CCursor::IsTrig(...)` and `CCursor::IsPush(touchIndex)`
   (0x2ee9a8, 0x2ee924, 0x2ee89c). These read per-touch byte arrays in the `CCursor` singleton
   (GOT 0xac1f68): trigger at `+0x40+i`, push at `+0x4a+i`, and the touch count at `+0x14`.
3. Updates the pressed, released and long-tap state and plays the automatic button animation. The press
   (shrink) animation runs while the button is pushed. The release starts the particle effect and makes
   `IsRelease` true for the screen's control code, for example `CMenuTitle::control` (0x3407e0).

## Approach

Navigation uses a reserved **navigation touch index**, so the game's own button logic plays the animations
and runs the actions. This matches a real tap, but the press and release can be separated in time.

1. **Registry.** The hand-ported `StInfoSSAE::isHit` (lift/pad_nav_port.cpp), which every button's `Action` calls each frame, records each button that has a touch bound, is active and is
   visible this frame, with its touch rectangle in screen space. The registry is rebuilt every frame, so it
   always matches the screen. Buttons in inactive windows or groups drop out on their own.
2. **Focus.** The navigator keeps one focused button (by pointer, checked against the registry each frame).
   For that button, `isHit` reports a hit for the navigation index and `CCursor::IsPush` reports pushed, which
   plays the shrink animation. The long-tap counter is held at zero while focused, so no "details" popup opens.
3. **Confirm.** For one frame `IsRelease` reports a release for the navigation index. The game plays the particle
   effect and runs the button's action, as for a tap.
4. **Blur.** When focus moves, the old button gets no hit, so it returns to its normal size.
5. **Movement.** Spatial navigation over the registry rectangles. Pick the nearest centre in the pressed direction
   within a 45° cone, with distance along the axis weighted below distance across it. Wrap around if nothing
   lies in that direction. Tab order is the screen order, top to bottom then left to right.
6. **Input.** Keyboard, gamepad d-pad and left stick (with a dead zone and repeat delay) feed the navigator in
   `game_main.cpp`. A tap or mouse click clears focus, so touch keeps working unchanged.

All other touch indices go to the original functions, so real touches are not affected.

## Open questions

- Scroll lists (`ScrollModule`, `WindowManager::ButtonDataMgr`) may need focus to scroll the list.
  `ButtonDataMgr::setLinesForPad` suggests the game already has some pad support to reuse there.
- Field and battle screens use `VirtualPad` and `CJoyPad`, which already take controller input. Navigation is
  only for the touch menus.
- `CommonDialog` buttons and the `CBackButton` / `BackButton` classes need checking: they may not go through
  `StInfoSSAE::Action`.
