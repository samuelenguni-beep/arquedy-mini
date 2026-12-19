#include "NimBLECompat.h"
#include <cassert>
#ifndef _MSC_VER
static_assert(__cplusplus >= 201703L, "Check build_opt.h");
#endif

struct Base {};
struct Handler : Base {};
struct LegacyServer {
  Base* saved=nullptr;
  void setCallbacks(Base* cb, bool destroy=true){assert(!destroy);saved=cb;}
};
struct LegacyMedia {
  Base* saved=nullptr;
  void setCallbacks(Base* cb){saved=cb;}
};
struct Modern {
  Base* saved=nullptr;
  void setCallbacks(Base& cb){saved=&cb;}
  void setCallbacks(Base&&)=delete;
};
int main(){
  Handler cb,sub;
  LegacyServer server;
  LegacyMedia media;
  Modern newServer,newMedia;
  phone::bindServer(server,cb);
  phone::bindServer(newServer,cb);
  phone::bindMedia(media,sub);
  phone::bindMedia(newMedia,sub);
  assert(server.saved==&cb && newServer.saved==&cb);
  assert(media.saved==&sub && newMedia.saved==&sub);
}
