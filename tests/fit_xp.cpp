#include <cassert>
#include <cstdio>
#include <map>
#include <string>
#include "../ArquedyMini/Life.h"
using namespace arq;
struct Memory {
  std::map<std::string,std::string> data;
  bool full=false;
  size_t getBytesLength(const char *k){return data[k].size();}
  size_t getBytes(const char *k,void *out,size_t n){
    if(data[k].size()!=n)return 0;
    memcpy(out,data[k].data(),n);return n;
  }
  size_t putBytes(const char *k,const void *src,size_t n){
    if(full)return 0;
    data[k].assign(static_cast<const char*>(src),n);return n;
  }
};
struct Old {uint32_t magic,seq;Pet pet;Life life;uint32_t crc;};
int main(){
  static_assert(offsetof(Old,crc)==offsetof(Save,credited),"layout anterior");
  Memory m;
  Save old;old.seq=7;old.magic=0x41525104;old.pet.xp=123;old.life.coins=44;
  old.credited=old.checksum(offsetof(Old,crc));
  m.putBytes("v4a",&old,sizeof(Old));
  Save s;loadSlot(m,"v4a",s);
  assert(s.valid()&&s.pet.xp==123&&s.life.coins==44&&!s.credited);
  const char *a="abcd12345678",*b="bbbb12345678";
  assert(creditFit(m,s,a,92)==92&&s.pet.xp==215);
  assert(!creditFit(m,s,a,92)&&!creditFit(m,s,a,90));
  Save reboot;loadSlot(m,"v4a",reboot);
  assert(creditFit(m,reboot,a,92)==92&&reboot.pet.xp==215);
  reboot.seq++;reboot.crc=reboot.checksum();
  m.putBytes("v4b",&reboot,sizeof reboot);
  Save next;loadSlot(m,"v4b",next);
  assert(next.valid()&&!creditFit(m,next,a,92)&&next.pet.xp==215);
  assert(creditFit(m,next,a,98)==6);
  m.full=true;assert(creditFit(m,next,b,10)<0&&next.pet.xp==221);
  m.full=false;assert(creditFit(m,next,b,10)==10);
  assert(!creditFit(m,next,a,98)&&creditFit(m,next,a,99)==1&&next.pet.xp==232);
  m.data["v4a"][10]^=1;Save bad;loadSlot(m,"v4a",bad);assert(!bad.valid());
  puts("XP Fit OK");
}
