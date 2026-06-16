#pragma once

#include <string>
#include <logos_module_context.h>

// Forum Comms — the delivery layer between Forum App and logos-delivery.
//
// Stub: publish/subscribe methods are structurally correct but do not yet
// route through logos-delivery. Wire the TODO sections below once the
// logos-delivery C++ SDK is available.
class ForumCommsImpl : public LogosModuleContext {
public:
    ForumCommsImpl() = default;
    ~ForumCommsImpl() = default;

    // Publish a post to a topic. In production this forwards to logos-delivery
    // which fans out to all topic subscribers across the network.
    void publishPost(const std::string &topic,
                     const std::string &content,
                     const std::string &sender_id);

    // Subscribe to receive posts on a topic. logos-delivery will route
    // incoming posts to this node and trigger postReceived events.
    void subscribeTopic(const std::string &topic);

    void unsubscribeTopic(const std::string &topic);

    // Returns the local node's identity string from logos-delivery.
    // Empty until the delivery layer has initialised.
    std::string getIdentity();

// clang-format off
logos_events:
    // Fired when a post arrives from the network (or locally in stub mode).
    void postReceived(const std::string &topic,
                      const std::string &content,
                      const std::string &sender_id);

    // Fired once the delivery layer has assigned a local identity.
    void identityReady(const std::string &identity);
// clang-format on

private:
    std::string identity_;
};
