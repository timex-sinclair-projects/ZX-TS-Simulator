#include "bus.h"
#include "menu.h"
#include "print.h"
//#include "zx97rom.h"
//#include "ASCI.h"

const char menuSetAddress[] PROGMEM       = "Set address bus";
const char menuSetData[] PROGMEM          = "Set data bus";
const char menuGetMemory[] PROGMEM        = "Get Memory";
const char menuInPort[] PROGMEM           = "In Port";
const char menuOutPort[] PROGMEM          = "Out Port";
const char menuDumpMemory[] PROGMEM       = "Dump memory";
const char menuWriteRam[] PROGMEM         = "Write RAM";
const char menuTestRam[] PROGMEM          = "Test RAM";
const char menuHsyncOn[] PROGMEM          = "HYSNC on";
const char menuVsyncOn[] PROGMEM          = "VSYNC off";
const char menuNmiOn[] PROGMEM            = "NMI on";
const char menuNmiOff[] PROGMEM           = "NMI off";
const char menuControlOn[] PROGMEM        = "Control on";
const char menuControlOff[] PROGMEM       = "Control off";
const char menuTakeBus[] PROGMEM          = "Take bus";
const char menuReleaseBus[] PROGMEM       = "Release bus";
const char menuReset[] PROGMEM            = "Reset";
const char menuBurnRom[] PROGMEM          = "Burn ROM";
const char menuDebugOnOff[] PROGMEM       = "Debug on/off";
const char menuShowBus[] PROGMEM          = "Show bus state";

void cmdSetAddress();
void cmdSetData();
void cmdGetMemory();
void cmdInPort();
void cmdOutPort();
void cmdWriteRam();
void cmdTestRam();
void cmdDumpMemory();
void cmdHsyncOn();
void cmdVsyncOn();
void cmdNmiOn();
void cmdNmiOff();
void cmdControlOn();
void cmdControlOff();
void cmdTakeBus();
void cmdReleaseBus();
void cmdReset();
void cmdBurnRom();
void cmdDebugOnOff();
void cmdShowBus();

const char title[] PROGMEM = "ZX97 tester";

const prog_commandtype commands[] PROGMEM = {
  { 'A', menuSetAddress,      cmdSetAddress },
  { 'B', menuBurnRom,         cmdBurnRom },
  { 'D', menuSetData,         cmdSetData },
  { 'G', menuGetMemory,       cmdGetMemory },
  { 'I', menuInPort,          cmdInPort },
  { 'O', menuOutPort,         cmdOutPort },
  { 'H', menuHsyncOn,         cmdHsyncOn },
  { 'M', menuNmiOff,          cmdNmiOff },
  { 'N', menuNmiOn,           cmdNmiOn },
  { 'Q', menuControlOn,       cmdControlOn },
  { 'P', menuControlOff,      cmdControlOff },
  { 'R', menuReset,           cmdReset },
  { 'T', menuTestRam,         cmdTestRam },
  { 'V', menuVsyncOn,         cmdVsyncOn },
  { 'W', menuWriteRam,        cmdWriteRam },
  { 'X', menuDumpMemory,      cmdDumpMemory },
  { 'Y', menuTakeBus,         cmdTakeBus },
  { 'Z', menuReleaseBus,      cmdReleaseBus },
  { '!', menuDebugOnOff,      cmdDebugOnOff },
  { '?', menuShowBus,         cmdShowBus },
  { '\0' } // DONT REMOVE THIS "END OF MENU" MARKER
};

System dut;

void setup() {
  Serial.begin(9600);

  // use this if we want to be a slave CPU  
  //dut.begin(false, true);

  // use this if there is no CPU at all
  dut.begin(true, false);
}

void loop() {
  runcmd_P(title, commands);
}

void cmdDebugOnOff() {
  dut.debug = !dut.debug;
  print_P(PSTR("Debug "));
  if(dut.debug) print_P(PSTR("on"));
  else          print_P(PSTR("off"));
  println();
}

void cmdSetAddress() {
  uint16_t address = getparam_uint();
  if(address == -1) {
    print_P(PSTR("Invalid address"));
    println();
    return;
  }
  
  dut.address.set(address);
}

void cmdSetData() {
  uint16_t data = getparam_uint();
  if(data == -1) {
    print_P(PSTR("Invalid data"));
    println();
    return;
  }

  dut.data.mode_output();
  dut.data.write(data & 0xff);
}

void cmdWriteRam() {
  uint16_t address = getparam_uint(1);
  if(address == -1) {
    print_P(PSTR("Invalid address"));
    println();
    return;
  }
  uint16_t data = getparam_uint(2);
  if(data == -1) {
    print_P(PSTR("Invalid data"));
    println();
    return;
  }

  print_P(PSTR("Setting RAM @"));
  print(address);
  print_P(PSTR("="));
  print(data);
  println();

  dut.write_memory(address, data);
}

void cmdTestRam() {
  uint16_t address = getparam_uint(1);
  if(address == -1) {
    print_P(PSTR("Invalid address"));
    println();
    return;
  }
  uint16_t len = getparam_uint(2);
  if(len == -1) {
    len = 100;
  }
  
  print_P(PSTR("Testing RAM @"));
  print(address);
  print_P(PSTR(" "));
  print(len);
  print_P(PSTR(" bytes"));
  println();

  dut.test_ram(address, len);
}

void cmdDumpMemory() {
  uint16_t address = getparam_uint(1);
  if(address == -1) {
    print_P(PSTR("Invalid address"));
    println();
    return;
  }
  uint16_t len = getparam_uint(2);
  if(len == -1) {
    len = 100;
  }

  print_P(PSTR("Dumping Memory @"));
  print(address);
  print_P(PSTR(" "));
  print(len);
  print_P(PSTR(" bytes"));
  println();

  dut.dump_memory(address, len);
}

void printhexalt(int value) {
  print("(0x");
  printhex(value);
  print(")");
}

void cmdGetMemory() {
  uint16_t address = getparam_uint(1);
  if(address == -1) {
    print_P(PSTR("Invalid address"));
    println();
    return;
  }
  
  int16_t data = dut.read_memory(address);

  print_P(PSTR("Getting RAM @"));
  print(address);
  printhexalt(address);
  print_P(PSTR("="));
  print(data);
  printhexalt(data);
  println();
}

void cmdInPort() {
  uint16_t address = getparam_uint(1);
  if(address == -1) {
    print_P(PSTR("Invalid address"));
    println();
    return;
  }
  
  int16_t data = dut.read_port(address);

  print_P(PSTR("Getting port @"));
  print(address);
  printhexalt(address);
  print_P(PSTR("="));
  print(data);
  printhexalt(data);
  println();
}

void cmdOutPort() {
  uint16_t address = getparam_uint(1);
  if(address == -1) {
    print_P(PSTR("Invalid address"));
    println();
    return;
  }
  uint16_t data = getparam_uint(2);
  if(data == -1) {
    print_P(PSTR("Invalid data"));
    println();
    return;
  }

  print_P(PSTR("Setting port @"));
  print(address);
  print_P(PSTR("="));
  print(data);
  println();

  dut.write_port(address, data);
}

void cmdReset() {
  dut.reset();
}

void cmdHsyncOn() {
  print_P(PSTR("Hsync On"));
  dut.write_port(0, 0);
}

void cmdVsyncOn() {
  print_P(PSTR("Vsync On"));
  dut.read_port(0xfe);
}

void cmdNmiOn() {
  print_P(PSTR("Nmi On"));
  dut.write_port(0xfe, 0);
}

void cmdNmiOff() {
  print_P(PSTR("Nmi Off"));
  dut.write_port(0xfd, 0);
}

void cmdControlOn() {
  char ch = toupper(getparam_char());
  switch(ch) {
    case 'B': 
      print_P(PSTR("BusRq On"));
      dut.control.busrq(true);
      return;
    case 'M': 
      print_P(PSTR("MemRq On"));
      dut.control.memrq(true);
      return;
    case 'F': 
      print_P(PSTR("Refresh On"));
      dut.control.refresh(true);
      return;
    case 'R': 
      print_P(PSTR("Read On"));
      dut.control.rd(true);
      return;
    case 'W': 
      print_P(PSTR("Write On"));
      dut.control.wr(true);
      return;
    default:
      print_P(PSTR("Unknown signal "));
      //print(ch);
      break;
  }
}

void cmdControlOff() {
  char ch = toupper(getparam_char());
  switch(ch) {
    case 'B': 
      print_P(PSTR("BusRq Off"));
      dut.control.busrq(false);
      return;
    case 'M': 
      print_P(PSTR("MemRq Off"));
      dut.control.memrq(false);
      return;
    case 'F': 
      print_P(PSTR("Refresh Off"));
      dut.control.refresh(false);
      return;
    case 'R': 
      print_P(PSTR("Read Off"));
      dut.control.rd(false);
      return;
    case 'W': 
      print_P(PSTR("Write Off"));
      dut.control.wr(false);
      return;
    default:
      print_P(PSTR("Unknown signal "));
      //print(ch);
      break;
  }
}

void cmdTakeBus() {
  print_P(PSTR("TakeBus"));
  dut.take_bus();
}

void cmdReleaseBus() {
  print_P(PSTR("ReleaseBus"));
  dut.release_bus();
}

bool waitforburn(unsigned char* address, unsigned char data) {
  const unsigned long BURN_TIMEOUT = 1000;
  
  unsigned long current = 0;
  unsigned long started = millis();
  while(dut.read_memory(address) != data) {
    if((current = millis()) - started >= BURN_TIMEOUT) {
      Serial.println("!!!!EEPROM write failed");
      return false;
    }
  }
  return true;
}
  
void cmdBurnRom() {
  /*
  //#define ROMNAME zx97rom
  #define ROMNAME ASCI
  
  unsigned int len = sizeof(ROMNAME);
  unsigned char* source_address = ROMNAME;
  //unsigned char* target_address = 32768;
  unsigned char* target_address = 0;
  print_P(PSTR("Burning ROM len="));
  print(len);
  println(); 

  while(len-- > 0) {
    unsigned char data = pgm_read_byte(source_address++);
    dut.write_memory(target_address, data);
    if(!waitforburn(target_address, data)) return;
    ++target_address;
  }
  // max array size is 32767 but we need 32768
  // so make our array one smaller and explicitly pad with a zero here
  //dut.write_memory(target_address, 0);
  dut.write_memory(target_address, 0xff);
  */
}

void cmdShowBus() {
  print("ADDRESS = ");
  print(dut.address.get());
  println();
  print("DATA = ");
  print(dut.data.read());
  println();
  print("M1 = ");
  print(dut.control.is_m1());
  println();
  print("RD = ");
  print(dut.control.is_rd());
  println();
  print("WR = ");
  print(dut.control.is_wr());
  println();
  print("MREQ = ");
  print(dut.control.is_memrq());
  println();
  print("REFRESH = ");
  print(dut.control.is_refresh());
  println();
  print("WAIT = ");
  print(dut.control.is_wait());
  println();
  print("ROMCS = ");
  print(dut.control.is_romcs());
  println();
  print("RAMCS = ");
  print(dut.control.is_ramcs());
  println();
}
