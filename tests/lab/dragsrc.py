# Wayland drag source and drop target (GTK4, like Nautilus). argv: log, files...
import sys,gi
gi.require_version('Gtk','4.0'); gi.require_version('Gdk','4.0')
from gi.repository import Gtk,Gdk,Gio,GLib
log=open(sys.argv[1],'w'); fs=[Gio.File.new_for_path(p) for p in sys.argv[2:]]
def lg(*a): print(*a,file=log,flush=True)
def act(app):
    w=Gtk.ApplicationWindow(application=app,title='dragsrc',default_width=500,default_height=500); b=Gtk.Label(label='drag me'); w.set_child(b)
    s=Gtk.DragSource(actions=Gdk.DragAction.COPY); s.connect('prepare',lambda *a:Gdk.ContentProvider.new_for_value(Gdk.FileList.new_from_list(fs)))
    s.connect('drag-begin',lambda *a:lg('begin')); s.connect('drag-end',lambda s,d,x:lg('end',d.get_selected_action())); s.connect('drag-cancel',lambda s,d,r:lg('cancel',r) or False); b.add_controller(s)
    t=Gtk.DropTarget.new(Gdk.FileList,Gdk.DragAction.COPY); t.connect('enter',lambda *a:lg('target enter') or Gdk.DragAction.COPY); t.connect('drop',lambda t,v,x,y:lg('target drop',[f.get_path() for f in v.get_files()]) or True); w.add_controller(t); w.present()
a=Gtk.Application(application_id='lab.dragsrc',flags=Gio.ApplicationFlags.NON_UNIQUE); a.connect('activate',act); a.run([])
