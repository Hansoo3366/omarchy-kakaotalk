-- Local fixes on top of kakaotalk.lua (kept apart: install.sh overwrites that file).

-- KakaoTalk under Wine moves focus between its windows many times when a menu
-- or tooltip opens and closes, and Hyprland warps the cursor on focus changes,
-- so the mouse jumped. Turn warps off only while a Wine window is focused.
local default_no_warps = hl.get_config("cursor.no_warps") == true
local current = default_no_warps

local function set_no_warps(want)
  if want ~= current then
    current = want
    hl.config({ cursor = { no_warps = want } })
  end
end

local function is_wine_window(window) return window ~= nil and window.xwayland and window.class == "steam_proton" end

-- When KakaoTalk hides, Wine asks to activate its own hidden 160x20 desktop window
-- just after another app got the focus, and the mouse was warped onto it (top left
-- of the screen). So warps come back a moment later, not at once.
local function update(window)
  if is_wine_window(window) then
    set_no_warps(true)
  elseif current ~= default_no_warps then
    hl.timer(function()
      if not is_wine_window(hl.get_active_window()) then set_no_warps(default_no_warps) end
    end, { timeout = 500, type = "oneshot" })
  end
end

hl.on("window.active", function(window)
  -- Brief gaps with no focused window happen between KakaoTalk's own popups.
  if window then update(window) end
end)
update(hl.get_active_window())

-- KakaoTalk closes profiles, photo viewers, menus and pickers as soon as they
-- lose focus. With focus-follows-mouse, a one pixel mouse move over another
-- KakaoTalk window took the focus and closed them. While KakaoTalk has the focus
-- and more than one window open, focus moves on click only, as on Windows.
local default_follow_mouse = hl.get_config("input.follow_mouse") or 1
local current_follow_mouse = default_follow_mouse

local function is_wine(window)
  return window ~= nil and window.xwayland == true and window.class == "steam_proton"
end

-- See "KakaoTalk opens its own main window" below.
local PARKED = "special:kakaotalk-parked"
local function is_parked(window) return window.workspace ~= nil and window.workspace.name == PARKED end

local function update_follow_mouse(closing)
  local want, count = default_follow_mouse, 0
  if is_wine(hl.get_active_window()) then
    for _, w in ipairs(hl.get_windows()) do
      -- Skip Wine's 160x20 desktop shell and tooltips.
      if is_wine(w) and not is_parked(w) and w.size.y > 48 and not (closing and w.address == closing.address) then count = count + 1 end
    end
    if count > 1 then want = 2 end
  end
  if want ~= current_follow_mouse then
    current_follow_mouse = want
    hl.config({ input = { follow_mouse = want } })
  end
end

hl.on("window.active", function() update_follow_mouse() end)
hl.on("window.open", function() update_follow_mouse() end)
hl.on("window.close", function(window) update_follow_mouse(window) end)
update_follow_mouse()

-- KakaoTalk's windows have fixed, phone-like sizes: float them like on Windows
-- instead of stretching the friend list or a photo over half the screen.
o.window({ class = "^steam_proton$", title = "^(카카오톡|KakaoTalk)$" }, { float = true })
local function is_kakaotalk(window)
  if not is_wine(window) then return false end
  local f = io.open("/proc/" .. tostring(window.pid) .. "/cmdline", "r")
  local cmd = f and f:read("*a") or ""
  if f then f:close() end
  return cmd:find("KakaoTalk%.exe") ~= nil
end

-- Chats must float from the start: one that opened tiled for a moment took over the
-- place of a maximized window. Games share the class, and a rule cannot tell them apart,
-- so it is on while KakaoTalk has the focus and shortly after (a clicked notification
-- closes before its chat opens).
local float_chats = hl.window_rule({ match = { class = "^steam_proton$", xwayland = true }, float = true })
local float_chats_wanted = false
local function update_float_chats(window)
  float_chats_wanted = is_kakaotalk(window)
  if float_chats_wanted then
    float_chats:set_enabled(true)
  else
    hl.timer(function()
      if not float_chats_wanted then float_chats:set_enabled(false) end
    end, { timeout = 3000, type = "oneshot" })
  end
end
hl.on("window.active", function(window)
  if window then update_float_chats(window) end
end)
update_float_chats(hl.get_active_window())

-- A new-message notification is an untitled KakaoTalk window. While another app is
-- in use it must not take the keyboard, or typing lands in the notification.
local quiet_popups = hl.window_rule({
  match = { class = "^steam_proton$", title = "^$", xwayland = true },
  no_initial_focus = true,
  suppress_event = "activate activatefocus",
})
local function update_quiet_popups(window) quiet_popups:set_enabled(not is_wine(window)) end
hl.on("window.active", function(window)
  -- No focused window for a moment between KakaoTalk's own popups: keep as is.
  if window then update_quiet_popups(window) end
end)
update_quiet_popups(hl.get_active_window())

-- The same for chat windows: a new message makes KakaoTalk activate its chat window, which
-- brought it to the front with the focus while typing elsewhere. Clicking a window, the
-- dock and Alt+Tab do not go through this, and within KakaoTalk the rule is off.
local quiet_chats = hl.window_rule({
  match = { class = "^steam_proton$", title = "negative:^(|카카오톡|KakaoTalk)$", xwayland = true },
  no_initial_focus = true,
  focus_on_activate = false,
  suppress_event = "activate activatefocus",
})
local function update_quiet_chats(window) quiet_chats:set_enabled(not is_wine(window)) end
hl.on("window.active", function(window)
  if window then update_quiet_chats(window) end
end)
update_quiet_chats(hl.get_active_window())

-- Now and then KakaoTalk is the active window but X11 has no keyboard focus, so typing
-- does nothing. Check once shortly after a KakaoTalk window becomes active.
local focus_check_pending = false
hl.on("window.active", function(window)
  if not is_wine(window) or focus_check_pending then return end
  focus_check_pending = true
  hl.timer(function()
    focus_check_pending = false
    if is_wine(hl.get_active_window()) then
      hl.exec_cmd(os.getenv("HOME") .. "/.local/bin/omarchy-kakaotalk-focus-fix")
    end
  end, { timeout = 120, type = "oneshot" })
end)

-- On a floating workspace Omarchy takes a maximized window back to its own size as soon
-- as any other window opens there. KakaoTalk opens one for every chat, menu, tooltip and
-- notification, so the browser shrank each time. Skip that while one of them (or the
-- Hangul input popup) opens: they float above the maximized window.
-- Omarchy does it on window.open, which follows window.open_early at once.
local opening = false
hl.on("window.open_early", function(window)
  if not is_wine(window) and not (window.xwayland and window.class == "fcitx") then
    opening = false
    return
  end
  opening = true
  hl.timer(function() opening = false end, { timeout = 1, type = "oneshot" })
end)

-- Reached through a global, so that a config reload does not wrap the wrapper.
kakaotalk_default_fullscreen = kakaotalk_default_fullscreen or hl.dsp.window.fullscreen
hl.dsp.window.fullscreen = function(opts)
  if opening and type(opts) == "table" and opts.mode == "maximized" and opts.action == "unset" then
    return hl.dsp.no_op()
  end
  return kakaotalk_default_fullscreen(opts)
end

-- Hyprland draws some floating windows above a maximized one (those opened or focused
-- after it was maximized) even while they are below it in the stacking order: after the
-- dock or Alt+Tab brought them up, or after a click on the maximized window. They were
-- in plain sight, but every click went to the maximized window. Raise them for real.
-- Only KakaoTalk's own windows are touched. Nothing is reordered when they are above already.
local function raise_over_maximized()
  local active = hl.get_active_window()
  if not active or not active.workspace then return end
  local windows, top = hl.get_workspace_windows(tostring(active.workspace.id)), 0
  for i, w in ipairs(windows) do
    if w.fullscreen == 1 then top = i end
  end
  local raise = {}
  for i = 1, top - 1 do
    local w = windows[i]
    if is_wine(w) and w.floating and w.allowed_over_fullscreen and (w.fullscreen or 0) == 0 then table.insert(raise, w.address) end
  end
  -- Those already above go last, so that they stay above the raised ones.
  if #raise == 0 then return end
  for i = top + 1, #windows do
    if windows[i].floating then table.insert(raise, windows[i].address) end
  end
  for _, address in ipairs(raise) do
    if address ~= active.address then hl.dispatch(hl.dsp.window.alter_zorder({ mode = "top", window = "address:" .. address })) end
  end
  if active.floating and active.fullscreen ~= 1 then
    hl.dispatch(hl.dsp.window.alter_zorder({ mode = "top", window = "address:" .. active.address }))
  end
end
hl.on("window.active", function(window)
  -- A maximized window may be getting the focus from a press on its title bar: see below.
  if is_wine(window) and window.fullscreen ~= 1 then hl.timer(raise_over_maximized, { timeout = 1, type = "oneshot" }) end
end)

-- Hyprland keeps floating windows above a maximized one even when that one is clicked.
-- As on Windows, a click on a maximized window puts KakaoTalk's windows behind it. On
-- click only: with focus-follows-mouse, just moving the mouse off a chat would hide it.
-- Untitled windows stay: a new-message notification must not vanish at the next click.
local function pointer_inside(window)
  local p = hl.get_cursor_pos()
  if not p then return false end
  local x, y = p.x - window.at.x, p.y - window.at.y
  return x >= 0 and y >= 0 and x < window.size.x and y < window.size.y
end
local function lower_behind_maximized()
  local active = hl.get_active_window()
  if not active or active.fullscreen ~= 1 or is_wine(active) or not active.workspace then return end
  -- A click on the bar is not a click on the window.
  if not pointer_inside(active) then return end
  -- Topmost first, so that they keep their order among themselves.
  local windows = hl.get_workspace_windows(tostring(active.workspace.id))
  for i = #windows, 1, -1 do
    local w = windows[i]
    if is_wine(w) and w.floating and not w.pinned and w.allowed_over_fullscreen and (w.title or "") ~= "" then
      hl.dispatch(hl.dsp.window.alter_zorder({ mode = "bottom", window = "address:" .. w.address }))
    end
  end
end
-- Title bars swallow the click, so the bind below never sees one there. The click does
-- put the maximized window over the ones drawn above it, which is how to tell. Wait for
-- the pointer to leave the title bar: restacking during the press starts a window drag.
hl.timer(function()
  local workspace, active = hl.get_active_workspace(), hl.get_active_window()
  if not workspace or not workspace.has_fullscreen or not active or active.fullscreen ~= 1 or not active.workspace then return end
  if not pointer_inside(active) then return end
  for _, w in ipairs(hl.get_workspace_windows(tostring(active.workspace.id))) do
    if w.address == active.address then return end
    if is_wine(w) and w.floating and w.allowed_over_fullscreen then
      lower_behind_maximized()
      raise_over_maximized()
      return
    end
  end
end, { timeout = 50, type = "repeat" })

hl.bind("mouse:272", function()
  -- The click moves the focus after this.
  hl.timer(function()
    local active = hl.get_active_window()
    if not active or not pointer_inside(active) then return end
    lower_behind_maximized()
    raise_over_maximized()
  end, { timeout = 30, type = "oneshot" })
  return { ok = true, pass_event = true }
end, { description = "Put KakaoTalk behind a clicked maximized window" })

-- KakaoTalk draws its own title bar and close button; skip Omarchy's floating
-- title bar so there is only one "x".
o.window({ tag = "kakaotalk-app" }, { ["hyprbars:no_bar"] = true })

-- KakaoTalk opens its own main window whenever a message arrives while it is closed.
-- Unless the user asked for it (bar icon, Super+Shift+K or the app launcher, which all
-- end up in kakaotalk_show), keep it on a hidden workspace, away from focus.
local function is_main(window) return is_wine(window) and (window.title == "카카오톡" or window.title == "KakaoTalk") end
local function find_main()
  for _, w in ipairs(hl.get_windows()) do
    if is_main(w) then return w end
  end
end

local park_rule = hl.window_rule({
  match = { class = "^steam_proton$", title = "^(카카오톡|KakaoTalk)$", xwayland = true },
  workspace = PARKED .. " silent",
  no_initial_focus = true,
  suppress_event = "activate activatefocus",
})
local show_until = 0
local function update_park_rule()
  -- The login window has the same title: the main window that follows it is wanted.
  park_rule:set_enabled(os.time() >= show_until and not is_main(hl.get_active_window()))
end
hl.on("window.active", update_park_rule)
update_park_rule()
-- One request shows one window. Only a cold start keeps its time: login comes first.
local cold_start = false
hl.on("window.open", function(window)
  if is_main(window) and not cold_start then
    show_until = 0
    update_park_rule()
  end
end)

-- Global: the launcher and the bar icon call these through "hyprctl eval".
-- seconds: how long a main window that opens counts as asked for.
function kakaotalk_show(seconds)
  show_until = os.time() + (seconds or 15)
  cold_start = (seconds or 15) > 15
  update_park_rule()
  hl.timer(update_park_rule, { timeout = ((seconds or 15) + 1) * 1000, type = "oneshot" })
  local main = find_main()
  if not main then return false end
  local target = "address:" .. main.address
  if is_parked(main) then
    local workspace = hl.get_active_workspace()
    hl.dispatch(hl.dsp.window.move({ workspace = tostring(workspace and workspace.id or 1), window = target, follow = false }))
  end
  hl.dispatch(hl.dsp.focus({ window = target }))
  -- Focus alone leaves a floating window behind the others.
  hl.dispatch(hl.dsp.window.alter_zorder({ mode = "top", window = target }))
  return true
end

local launch_wait_until = 0
hl.on("window.open", function(window) if is_main(window) then launch_wait_until = 0 end end)

-- Super+Shift+K: show KakaoTalk, or hide it when it is in front.
function kakaotalk_toggle()
  local main, active = find_main(), hl.get_active_window()
  if main and active and active.address == main.address then
    show_until = 0
    -- kakaotalk.lua turns this into Alt+F4, which hides KakaoTalk; it keeps running.
    hl.dispatch(hl.dsp.window.close({ window = "address:" .. main.address }))
  elseif not kakaotalk_show() then
    -- Every start is one more KakaoTalk.exe; clicking again while it starts piled them up.
    if os.time() < launch_wait_until then
      hl.exec_cmd("notify-send -a KakaoTalk -t 3000 '카카오톡 켜는 중…'")
      return
    end
    launch_wait_until = os.time() + 20
    hl.exec_cmd("uwsm-app -- " .. os.getenv("HOME") .. "/.local/bin/omarchy-kakaotalk")
  end
end
o.bind("SUPER + SHIFT + K", "KakaoTalk", function() kakaotalk_toggle() end)

-- Feed the bar icon while KakaoTalk runs. The script exits if a copy is running.
local function start_status() hl.exec_cmd(os.getenv("HOME") .. "/.local/bin/omarchy-kakaotalk-status") end
hl.on("window.open", function(window)
  if is_wine(window) and (window.title == "카카오톡" or window.title == "KakaoTalk") then start_status() end
end)
start_status()

-- Drag KakaoTalk by its own title strip. Hyprland 0.57 advertises
-- _NET_WM_MOVERESIZE to X11 apps but ignores it, so Wine's title bar drag did
-- nothing. A press on the top strip (left of the window buttons) starts
-- Hyprland's own window drag; every other press goes to KakaoTalk untouched.
-- Hyprland ends the drag by itself on release.
local STRIP_HEIGHT, BUTTONS_WIDTH = 26, 130

local function in_title_strip()
  local w = hl.get_active_window()
  if not w or not w.xwayland or w.class ~= "steam_proton" or w.fullscreen == 2 then return false end
  local p = hl.get_cursor_pos()
  if not p or w.size.x < 300 or w.size.y < 300 then return false end
  local x, y = p.x - w.at.x, p.y - w.at.y
  return y >= 0 and y < STRIP_HEIGHT and x >= 0 and x < w.size.x - BUTTONS_WIDTH
end

local drag_bind = hl.bind("mouse:272", function()
  local ok, inside = pcall(in_title_strip)
  if not ok or not inside then return { ok = true, pass_event = true } end
  hl.dispatch(hl.dsp.window.drag())
end, { description = "Drag KakaoTalk by its title strip" })

local function update_drag_bind(window)
  drag_bind:set_enabled(window ~= nil and window.xwayland == true and window.class == "steam_proton")
end
hl.on("window.active", update_drag_bind)
update_drag_bind(hl.get_active_window())
