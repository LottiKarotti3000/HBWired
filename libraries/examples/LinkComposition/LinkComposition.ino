/*
 * LinkComposition.ino
 * Smoke tests for the fixed-capacity link composites.
 * Open the Serial Monitor at 115200 baud; the sketch reports PASS/FAIL.
 */
#define Support_HBWLink_InfoEvent
#include <HBWired.h>
#include <HBWLinkComposite.h>

uint8_t failures = 0;

void check(boolean condition, const char* name) {
  if (condition) {
    Serial.print(F("PASS: "));
  } else {
    Serial.print(F("FAIL: "));
    ++failures;
  }
  Serial.println(name);
}

class SenderSpy : public HBWLinkSender {
  public:
    uint8_t keyCalls;
    uint8_t infoCalls;
    SenderSpy() : keyCalls(0), infoCalls(0) {}
    void sendKeyEvent(HBWDevice*, uint8_t, uint8_t, boolean) { ++keyCalls; }
    void sendInfoEvent(HBWDevice*, uint8_t, uint8_t, uint8_t const * const) { ++infoCalls; }
};

class ReceiverSpy : public HBWLinkReceiver {
  public:
    uint8_t keyCalls;
    uint8_t infoCalls;
    ReceiverSpy() : keyCalls(0), infoCalls(0) {}
    void receiveKeyEvent(HBWDevice*, uint32_t, uint8_t, uint8_t, uint8_t, boolean) { ++keyCalls; }
    void receiveInfoEvent(HBWDevice*, uint32_t, uint8_t, uint8_t, uint8_t, uint8_t const * const) { ++infoCalls; }
};

void setup() {
  Serial.begin(115200);
  SenderSpy senderA;
  SenderSpy senderB;
  HBWLinkSenderComposite<2> senders;

  check(senders.add(&senderA), "register first sender");
  senders.sendKeyEvent(NULL, 1, 2, false);
  check(senderA.keyCalls == 1, "single sender receives key event");
  check(senderA.infoCalls == 0, "single sender has not received info event");

  check(senders.add(&senderB), "register second sender");
  senders.sendKeyEvent(NULL, 1, 2, false);
  check(senderA.keyCalls == 2 && senderB.keyCalls == 1,
        "composed senders both receive key event");
  uint8_t payload[] = {0x12, 0x34};
  senders.sendInfoEvent(NULL, 1, sizeof(payload), payload);
  check(senderA.infoCalls == 1 && senderB.infoCalls == 1,
        "composed senders both receive info event");
  check(!senders.add(&senderA), "duplicate sender registration rejected");
  SenderSpy senderC;
  check(!senders.add(&senderC), "sender capacity enforced");
  check(!senders.add(NULL), "null sender rejected");
  senders.clear();
  check(senders.size() == 0, "sender composite can be cleared");

  ReceiverSpy receiverA;
  ReceiverSpy receiverB;
  HBWLinkReceiverComposite<2> receivers;
  check(receivers.add(&receiverA), "register first receiver");
  receivers.receiveKeyEvent(NULL, 0x12345678UL, 1, 2, 3, true);
  check(receiverA.keyCalls == 1, "single receiver receives key event");
  check(receivers.add(&receiverB), "register second receiver");
  receivers.receiveKeyEvent(NULL, 0x12345678UL, 1, 2, 3, true);
  check(receiverA.keyCalls == 2 && receiverB.keyCalls == 1,
        "composed receivers both receive key event");
  receivers.receiveInfoEvent(NULL, 0x12345678UL, 1, 2, sizeof(payload), payload);
  check(receiverA.infoCalls == 1 && receiverB.infoCalls == 1,
        "composed receivers both receive info event");

  Serial.println(failures ? F("Link composition tests FAILED")
                          : F("All link composition tests PASSED"));
}

void loop() {}
