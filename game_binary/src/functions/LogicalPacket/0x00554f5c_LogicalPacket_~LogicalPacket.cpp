#include "LogicalPacket.h"  // the class is UdpLibrary::LogicalPacket
// 0x00554f5c LogicalPacket::~LogicalPacket
// 0x00554f5c
UdpLibrary::LogicalPacket::~LogicalPacket() throw() {  // 0x00554f5c, on the header (0x005e8ea8; before that PacketHandler::setVtable, a hand-written store of 0x005e8ea8 through stub_0x00554f5c_v), the compiler stores ??_7LogicalPacket@UdpLibrary@@6B@ itself
}
