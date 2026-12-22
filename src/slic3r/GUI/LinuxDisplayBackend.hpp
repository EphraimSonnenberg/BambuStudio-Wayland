#pragma once

#if defined(__WXGTK__)
typedef struct _GtkWidget GtkWidget;
#endif

namespace Slic3r {
namespace GUI {
#if defined(__WXGTK__)

enum class LinuxDisplayBackend { X11, Wayland, Unknown };

// Detect which display backend is in use at runtime.
// Must be called after gtk_init() / wxWidgets initialization.
LinuxDisplayBackend get_linux_display_backend();

// Convenience predicates.
bool is_running_on_wayland();
bool is_running_on_x11();

// GTK3 asks the compositor for a server-side title bar even when the window is
// undecorated (wxBORDER_NONE), so KWin draws one around borderless windows. Tell the
// compositor we draw our own frame instead. The top-level must already be realized.
// No-op on X11.
void suppress_server_side_decorations(GtkWidget *toplevel);

#endif // defined(__WXGTK__)
} // namespace GUI
} // namespace Slic3r
