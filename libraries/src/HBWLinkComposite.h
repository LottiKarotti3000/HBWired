/*
 * HBWLinkComposite.h
 *
 * Fixed-capacity, non-owning composites for dispatching link events to more
 * than one sender or receiver. Include HBWired.h before this file (or include
 * this file directly after HBWired.h).
 */
#ifndef HBWLinkComposite_h
#define HBWLinkComposite_h

#include "HBWired.h"

/*
 * A composite does not own its registered links. Every link must remain alive
 * for as long as it is registered. Capacity is fixed at compile time so adding
 * links does not allocate heap memory. add() returns false for a null pointer,
 * a duplicate, or a full composite.
 */
template<uint8_t maxLinks>
class HBWLinkSenderComposite : public HBWLinkSender {
  public:
    HBWLinkSenderComposite() : numLinks(0) {}

    boolean add(HBWLinkSender* link) {
      if (!link || numLinks >= maxLinks) return false;
      for (uint8_t i = 0; i < numLinks; ++i) {
        if (links[i] == link) return false;
      }
      links[numLinks++] = link;
      return true;
    }

    void clear() { numLinks = 0; }
    uint8_t size() const { return numLinks; }
    uint8_t capacity() const { return maxLinks; }

    void sendKeyEvent(HBWDevice* device, uint8_t srcChan,
                      uint8_t keyPressNum, boolean longPress) {
      for (uint8_t i = 0; i < numLinks; ++i)
        links[i]->sendKeyEvent(device, srcChan, keyPressNum, longPress);
    }

  #ifdef Support_HBWLink_InfoEvent
    void sendInfoEvent(HBWDevice* device, uint8_t srcChan, uint8_t length,
                       uint8_t const * const data) {
      for (uint8_t i = 0; i < numLinks; ++i)
        links[i]->sendInfoEvent(device, srcChan, length, data);
    }
  #endif

  private:
    HBWLinkSender* links[maxLinks];
    uint8_t numLinks;
};

/* Receiver counterpart of HBWLinkSenderComposite. Events are forwarded in
 * registration order to every registered receiver. */
template<uint8_t maxLinks>
class HBWLinkReceiverComposite : public HBWLinkReceiver {
  public:
    HBWLinkReceiverComposite() : numLinks(0) {}

    boolean add(HBWLinkReceiver* link) {
      if (!link || numLinks >= maxLinks) return false;
      for (uint8_t i = 0; i < numLinks; ++i) {
        if (links[i] == link) return false;
      }
      links[numLinks++] = link;
      return true;
    }

    void clear() { numLinks = 0; }
    uint8_t size() const { return numLinks; }
    uint8_t capacity() const { return maxLinks; }

    void receiveKeyEvent(HBWDevice* device, uint32_t senderAddress,
                         uint8_t senderChannel, uint8_t targetChannel,
                         uint8_t keyPressNum, boolean longPress) {
      for (uint8_t i = 0; i < numLinks; ++i)
        links[i]->receiveKeyEvent(device, senderAddress, senderChannel,
                                  targetChannel, keyPressNum, longPress);
    }

  #ifdef Support_HBWLink_InfoEvent
    void receiveInfoEvent(HBWDevice* device, uint32_t senderAddress,
                          uint8_t senderChannel, uint8_t targetChannel,
                          uint8_t length, uint8_t const * const data) {
      for (uint8_t i = 0; i < numLinks; ++i)
        links[i]->receiveInfoEvent(device, senderAddress, senderChannel,
                                   targetChannel, length, data);
    }
  #endif

  private:
    HBWLinkReceiver* links[maxLinks];
    uint8_t numLinks;
};

#endif /* HBWLinkComposite_h */
