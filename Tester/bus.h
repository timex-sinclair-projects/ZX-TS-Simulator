#include "menu.h"

template<int N>
struct Bus {
  int pins[N];
  
  explicit Bus() {}

  void begin(const int pins[]) {
    for(int i=0; i<N; i++) {
      this->pins[i] = pins[i];
    }
    mode_input();
    write(0);
  }

  void mode(int mode) {
    for(int i=0; i<N; i++) {
      pinMode(this->pins[i], mode);
    }
  }
  
  void mode_output() {
    mode(OUTPUT);
  }

  void mode_input() {
    mode(INPUT);
  }

  void mode_pullup() {
    mode(INPUT_PULLUP);
  }

  void write(const unsigned int data) {
    for(int i=0; i<N; i++) {
			const bool isset = (data & (1<<i)) != 0;
			digitalWrite(this->pins[i], isset ? HIGH : LOW);
    }
  }

  int read() {
    unsigned int value = 0;
		for(int i=0; i<N; i++) {
			const bool isset = digitalRead(this->pins[i]) == HIGH;
			value |= isset ? (1<<i) : 0;
    }
    return value;
  }
};

struct ControlSignals {
  const unsigned long BUS_TIMEOUT = 5000;
  const unsigned long DATA_TIMEOUT = 5000;

  const int CLK = 24;
  const int REFSH = 31;
  const int M1 = 32;
  const int RESET = 7;
  const int BUSRQ = 33;
  const int WAIT = 34;
  const int BUSAK = 35;
  const int WR = 36;
  const int RD = 37;
  const int IORQ = 38;
  const int MREQ = 39;
  const int ROMCS = 6;
  const int RAMCS = A14;

  bool master = false;
  bool includeM1 = false;
  bool includeRefresh = false;

  void begin(bool master, bool includeM1, bool includeRefresh) {
    this->master = master;
    this->includeM1 = includeM1;
    this->includeRefresh = includeRefresh;
    pinMode(MREQ, master ? OUTPUT : INPUT);
    pinMode(IORQ, master ? OUTPUT : INPUT); 
    pinMode(REFSH, master ? OUTPUT : INPUT); 
    pinMode(M1, master ? OUTPUT : INPUT);
    pinMode(WR, master ? OUTPUT : INPUT); 
    pinMode(RD, master ? OUTPUT : INPUT); 
    pinMode(BUSAK, master ? OUTPUT : INPUT);
    
    pinMode(BUSRQ, master ? INPUT : OUTPUT);
    pinMode(RESET, INPUT); 
    pinMode(WAIT, INPUT);
    pinMode(ROMCS, INPUT); 
    pinMode(RAMCS, INPUT); 

    reset();
  }

  void start_read() {
    digitalWrite(RD, LOW);
    digitalWrite(WR, HIGH);
  }

  void start_write() {
    digitalWrite(RD, HIGH);
    digitalWrite(WR, LOW);
  }

  void end_read_write() {
    digitalWrite(RD, HIGH);
    digitalWrite(WR, HIGH);
  }

  void start_memory() {
    digitalWrite(MREQ, LOW);
  }

  void end_memory() {
    digitalWrite(MREQ, HIGH);
  }

  void start_port() {
    digitalWrite(IORQ, LOW);
  }

  void end_port() {
    digitalWrite(IORQ, HIGH);
  }

  bool is_busrq() {
    return digitalRead(BUSRQ) == LOW;
  }

  bool is_busak() {
    return digitalRead(BUSAK) == LOW;
  }

  bool is_wait() {
    return digitalRead(WAIT) == LOW;
  }

  bool is_romcs() {
    return digitalRead(ROMCS) == LOW;
  }

  bool is_ramcs() {
    return digitalRead(RAMCS) == LOW;
  }

  bool is_rd() {
    return digitalRead(RD) == LOW;
  }

  bool is_wr() {
    return digitalRead(WR) == LOW;
  }

  bool is_m1() {
    return digitalRead(M1) == LOW;
  }

  bool is_memrq() {
    return digitalRead(MREQ) == LOW;
  }

  bool is_refresh() {
    return digitalRead(REFSH) == LOW;
  }

  void busak(bool on) {
    digitalWrite(BUSAK, on ? LOW : HIGH);
  }

  void busrq(bool on) {
    digitalWrite(BUSRQ, on ? LOW : HIGH);
  }

  void memrq(bool on) {
    digitalWrite(MREQ, on ? LOW : HIGH);
  }

  void refresh(bool on) {
    digitalWrite(REFSH, on ? LOW : HIGH);
  }

  void rd(bool on) {
    digitalWrite(RD, on ? LOW : HIGH);
  }  

  void wr(bool on) {
    digitalWrite(WR, on ? LOW : HIGH);
  }  

  void take_bus() {
    if(master) {
      Serial.print("Can't take the bus, you are the master");
      return;
    }
    busrq(true);
    unsigned long current = 0;
    unsigned long started = millis();
    while(!is_busak()) {
      if((current = millis()) - started >= BUS_TIMEOUT) {
        Serial.println("!!!!Bus not available");
        delay(1000);
        busrq(false);
        return;
      }
    }
    digitalWrite(WR, HIGH); 
    digitalWrite(RD, HIGH); 
    digitalWrite(MREQ, HIGH);
    digitalWrite(IORQ, HIGH);
    if(includeM1) digitalWrite(M1, HIGH);
    if(includeRefresh) digitalWrite(REFSH, HIGH); 
    pinMode(MREQ, OUTPUT);
    pinMode(IORQ, OUTPUT);
    pinMode(WR, OUTPUT); 
    pinMode(RD, OUTPUT);
    if(includeM1) pinMode(M1, OUTPUT);
    if(includeRefresh) pinMode(REFSH, OUTPUT); 
  }

  void release_bus() {
    pinMode(MREQ, INPUT);
    pinMode(IORQ, INPUT); 
    pinMode(WR, INPUT); 
    pinMode(RD, INPUT); 
    if(includeRefresh) pinMode(REFSH, INPUT); 
    if(includeM1) pinMode(M1, INPUT);
    digitalWrite(MREQ, LOW);
    digitalWrite(IORQ, LOW); 
    digitalWrite(WR, LOW); 
    digitalWrite(RD, LOW);
    if(includeRefresh) digitalWrite(REFSH, HIGH); 
    if(includeM1) digitalWrite(M1, HIGH);
    busrq(false);
  }
  
  void wait_for_bus() {
    unsigned long current = 0;
    unsigned long started = millis();
    while(is_busrq()) {
      busak(true);
      if((current = millis()) - started >= BUS_TIMEOUT) {
        Serial.println("!!!!Bus not available");
        delay(1000);
        busak(false);
        return;
      }
    }
    busak(false);
  }

  void wait_for_data() {
    unsigned long current = 0;
    unsigned long started = millis();
    while(is_wait()) {
      if((current = millis()) - started >= DATA_TIMEOUT) {
        Serial.println("!!!!Data not available");
        delay(1000);
        return;
      }
    }
  }

  void reset() {
    if(master) {
      digitalWrite(REFSH, HIGH);
      digitalWrite(M1, HIGH);
      digitalWrite(BUSAK, HIGH);
      end_memory();
      end_port();
      end_read_write();
    } else {
      digitalWrite(BUSRQ, HIGH);
      digitalWrite(MREQ, LOW);
      digitalWrite(IORQ, LOW);
      digitalWrite(WR, LOW);
      digitalWrite(RD, LOW);
      if(includeRefresh) digitalWrite(REFSH, HIGH); 
      if(includeM1) digitalWrite(M1, HIGH);
    }
  }
};

struct DataBus : public Bus<8> {
  const int D0 = 49;
  const int D1 = 48;
  const int D2 = 47;
  const int D3 = 44;
  const int D4 = 43;
  const int D5 = 45;
  const int D6 = 46;
  const int D7 = A13;

  const int data_pins[8] = {D0, D1, D2, D3, D4, D5, D6, D7};
  
  DataBus(): Bus<8>() {}

  void begin() {
    Bus<8>::begin(data_pins);
    reset();
  }

  void reset() {
    mode_input();
    write(0);
  }
};

struct AddressBus : public Bus<16> {
  const int A0 = 23;
  const int A1 = 22;
  const int A2 = 21;
  const int A3 = 20;
  const int A4 = 5;
  const int A5 = 4;
  const int A6 = 27;
  const int A7 = 28;
  const int A8 = 3;
  const int A9 = 2;
  const int A10 = 14;
  const int A11 = 15;
  const int A12 = 16;
  const int A13 = 17;
  const int A14 = 18;
  const int A15 = 19;

  const int address_pins[16] = {A0, A1, A2, A3, A4, A5, A6, A7, A8, A9, A10, A11, A12, A13, A14, A15};

  unsigned int current_address = 0;
  bool master = false;

  AddressBus(): Bus<16>() {}

  void begin(bool master) {
    this->master = master;
    Bus<16>::begin(address_pins);
    reset();
  }
  
  unsigned int  get() {
    return read();  
  }
  
  void set(unsigned int new_address) {
    current_address = new_address;
    write(current_address);
  }

  void inc() {
    current_address++;
    write(current_address);
  }

  void take_bus() {
    if(master) {
      Serial.print("Can't take the bus, you are the master");
      return;
    }
    mode_output();
  }

  void release_bus() {
    set(0);
    mode_input();
  }

  void reset() {
    if(master) mode_output();
    else mode_input();
    set(0);
  }
};

struct System {  
  ControlSignals control;
  AddressBus address;
  DataBus data;
  bool debug = false;
private:
  bool multimaster = false;
  bool master = false;
  bool has_control = false;
public:
  
  void begin(bool master, bool multimaster) {
    this->master = master;
    this->multimaster = multimaster;
    control.begin(master, true, true);
    address.begin(master);
    data.begin();
    reset();
  }

  void reset() {
    control.reset();
    address.reset();
    data.reset();
  }

  void take_bus() {
    if(master) {
      Serial.print("Can't take the bus, you are the master");
      return;
    }
    has_control = true;
    control.take_bus();
    address.take_bus();
  }

  void release_bus() {
    has_control = false;
    address.release_bus();
    control.release_bus();
  }

private:
  byte read_write(unsigned int target_address, byte value, bool memory, bool read) {
    if(multimaster && master) {
      if(debug) waitforkey("\r\nwait for bus...");
      control.wait_for_bus();
    }
    if(debug) waitforkey("\r\nset address...");
    address.set(target_address);
    if(debug) waitforkey("\r\nset mreq/iorq...");
    if(memory) control.start_memory();
    else control.start_port();
    if(read) {
      if(debug) waitforkey("\r\nset read...");
      control.start_read();
      if(debug) waitforkey("\r\nwait for data...");
      control.wait_for_data();
      if(debug) waitforkey("\r\nread...");
      value = data.read();
    }
    else {
      if(debug) waitforkey("\r\nset write...");
      control.start_write();
      data.mode_output();
      if(debug) waitforkey("\r\nwrite...");
      data.write(value);
      if(debug) waitforkey("\r\nwait for data...");
      control.wait_for_data();
    }
    if(debug) waitforkey("\r\nreset read/write...");
    control.end_read_write();
    data.mode_input();
    if(debug) waitforkey("\r\nreset mreq/iorq");
    if(memory) control.end_memory();
    else control.end_port();
    return value;
  }

  bool can_use_bus() {
    if(!master && !has_control) {
      Serial.print("Failed, you are not the master and you do not control the bus");
      return false;
    }
    return true;
  }
public:

  byte read_memory(unsigned int from_address) {
    if(!can_use_bus()) return 0;
    return read_write(from_address, 0, true, true);
  }

  byte read_port(unsigned int from_address) {
    if(!can_use_bus()) return 0;
    return read_write(from_address, 0, false, true);
  }

  void write_memory(unsigned int to_address, byte value) {
    if(!can_use_bus()) return;
    read_write(to_address, value, true, false);
  }

  void write_port(unsigned int to_address, byte value) {
    if(!can_use_bus()) return;
    read_write(to_address, value, false, false);
  }

  unsigned int test_ram(unsigned int from_address, unsigned int byte_count, byte* pattern = nullptr, int pattern_length = -1) {
    if(!can_use_bus()) return -1;

    byte default_pattern[3] = { 0x5A, 0xA5, 0xF0 };
    unsigned int to_address = from_address+byte_count;
    
    if(!pattern || pattern_length<=0) {
      pattern = default_pattern;
      pattern_length = sizeof(default_pattern);
    }
    
    byte pattern_index;

    pattern_index = 0;
    for(unsigned int ram_address=from_address; ram_address < to_address; ram_address++) {
       write_memory(ram_address, pattern[pattern_index]);
       if(++pattern_index >= pattern_length) pattern_index = 0;
    }
    
    pattern_index = 0;
    for(unsigned int ram_address=from_address; ram_address < to_address; ram_address++) {
      const byte value = read_memory(ram_address);
      const byte expected = pattern[pattern_index];
      if(value != expected) {
        Serial.print("Ram test failed at 0x");
        Serial.print(ram_address, HEX);
        Serial.print(" expected=");
        Serial.print(expected, HEX);
        Serial.print(" got=");
        Serial.print(value, HEX);
        Serial.println();
        //return ram_address;
        }
      else {
        //Serial.println(value, HEX);
      }
       if(++pattern_index >= pattern_length) pattern_index = 0;
    }
    return -1;
  }

  void dump_memory(unsigned int from_address, unsigned int byte_count) {
    if(!can_use_bus()) return;

    unsigned int to_address = from_address+byte_count;

    byte column = 0;
    char ascii[17] = "";
    for(unsigned int ram_address=from_address; ram_address < to_address; ram_address++) {
      byte value = read_memory(ram_address);
      Serial.print(value < 16 ? "0" : "");
      Serial.print(value, HEX);
      Serial.print(" ");
      ascii[column] = isprint(value) ? value : '.';
      ascii[column+1] = '\0';
      bool isend = ram_address+1 == to_address;
      if(++column >= 16 || isend) {
        if(isend) {
          while(++ram_address % 16) Serial.print("   ");
        }
        Serial.print("  ");
        Serial.println(ascii);
        column = 0;
        ascii[0] = '\0';
      }
    }
    Serial.println(ascii);
  }
};
