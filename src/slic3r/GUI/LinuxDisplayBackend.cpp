#include "LinuxDisplayBackend.hpp"

#if defined(__WXGTK__)

#include <gdk/gdk.h>
#include <gtk/gtk.h>

#ifdef wxHAVE_GDK_X11
#include <gdk/gdkx.h>
#endif

#ifdef wxHAVE_GDK_WAYLAND
#include <gdk/gdkwayland.h>
#endif

namespace Slic3r {
namespace GUI {

LinuxDisplayBackend get_linux_display_backend()
{
    static const LinuxDisplayBackend backend = []() -> LinuxDisplayBackend {
        GdkDisplay *display = gdk_display_get_default();
        if (!display)
            return LinuxDisplayBackend::Unknown;

#ifdef wxHAVE_GDK_WAYLAND
        if (GDK_IS_WAYLAND_DISPLAY(display))
            return LinuxDisplayBackend::Wayland;
#endif

#ifdef wxHAVE_GDK_X11
        if (GDK_IS_X11_DISPLAY(display))
            return LinuxDisplayBackend::X11;
#endif

        return LinuxDisplayBackend::Unknown;
    }();
    return backend;
}

bool is_running_on_wayland()
{
    return get_linux_display_backend() == LinuxDisplayBackend::Wayland;
}

bool is_running_on_x11()
{
    return get_linux_display_backend() == LinuxDisplayBackend::X11;
}

void suppress_server_side_decorations(GtkWidget *toplevel)
{
#ifdef wxHAVE_GDK_WAYLAND
    GdkWindow *window = toplevel ? gtk_widget_get_window(toplevel) : nullptr;
    if (window && GDK_IS_WAYLAND_WINDOW(window))
        gdk_wayland_window_announce_csd(window);
#else
    (void) toplevel;
#endif
}

} // namespace GUI
} // namespace Slic3r

#endif // defined(__WXGTK__)