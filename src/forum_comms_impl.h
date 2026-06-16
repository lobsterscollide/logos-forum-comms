#pragma once

#include <string>
#include <logos_module_context.h>

// Forum Comms — the delivery layer between Forum App and logos-delivery.
//
// Manages topic subscriptions and routes posts through logos-delivery.
// Topic addressing follows the scheme:
//   forum-level:  hash("Forum") + forum_name
//   topic-level:  hash("Forum") + forum_name + topic_name
//
// This encoding/decoding is handled by the forum_msgcodec module.
// Stub: publish/subscribe are structurally correct but do not yet call
// logos-delivery. Wire the TODO sections once the SDK is available.
class ForumCommsImpl : public LogosModuleContext {
public:
    ForumCommsImpl() = default;
    ~ForumCommsImpl() = default;

    // Publish a post to a forum topic.
    // author_id is the sender's public key (empty in stub).
    // Posts are signed by the sender's private key in production.
    void publishPost(const std::string &forum,
                     const std::string &topic,
                     const std::string &content,
                     const std::string &author_id);

    // Subscribe to all posts in a forum (forum-level topic address).
    void subscribeToForum(const std::string &forum);
    void unsubscribeFromForum(const std::string &forum);

    // Subscribe to a specific topic within a forum (topic-level address).
    void subscribeTopic(const std::string &forum, const std::string &topic);
    void unsubscribeTopic(const std::string &forum, const std::string &topic);

    // Returns the local node's identity (public key) from logos-delivery.
    // Empty until the delivery layer has initialised.
    std::string getIdentity();

// clang-format off
logos_events:
    // Fired when a post arrives from the network (or locally in stub mode).
    void postReceived(const std::string &forum,
                      const std::string &topic,
                      const std::string &content,
                      const std::string &author_id);

    // Fired once the delivery layer has assigned a local identity (public key).
    void identityReady(const std::string &identity);
// clang-format on

private:
    std::string identity_;
};
