#include "forum_comms_impl.h"

// Stub: routes posts locally so the stack is testable in Basecamp without
// a live logos-delivery peer. Replace the TODO sections with logos-delivery
// SDK calls once that API is available.

void ForumCommsImpl::publishPost(const std::string &topic,
                                 const std::string &content,
                                 const std::string &sender_id)
{
    // TODO: logos_delivery::publish(topic, content, sender_id)
    //
    // Stub: echo back to local subscribers immediately so the UI works
    // end-to-end without a network peer.
    postReceived(topic, content, sender_id);
}

void ForumCommsImpl::subscribeTopic(const std::string &topic)
{
    // TODO: logos_delivery::subscribe(topic, [this](auto &msg) {
    //     postReceived(msg.topic, msg.content, msg.sender_id);
    // })
    (void)topic;
}

void ForumCommsImpl::unsubscribeTopic(const std::string &topic)
{
    // TODO: logos_delivery::unsubscribe(topic)
    (void)topic;
}

std::string ForumCommsImpl::getIdentity()
{
    if (!identity_.empty())
        return identity_;

    // TODO: identity_ = logos_delivery::localIdentity()
    //       identityReady(identity_)
    //
    // Stub: return empty until wired to logos-delivery.
    return identity_;
}
