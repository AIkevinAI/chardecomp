class CClient {
public:
  /* 0000 */ char unknown_0000[0x30];
  /* 0030 */ int field_0030;

  int GetField30();
};

// OFFSET: 0x0041F54A
// FUNCTION: fn_00886
int CClient::GetField30() {
  return this->field_0030;
}
