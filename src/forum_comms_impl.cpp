#include "forum_comms_impl.h"

// Stub: routes posts locally so the full stack is testable in Basecamp
// without a live logos-delivery peer. Replace TODO sections with
// logos-delivery SDK calls once that API is available.
//
// Topic addressing (see forum_comms_impl.h and logos-forum-msgcodec):
//   forum address: hash("Forum") + forum_name
//   topic address: hash("Forum") + forum_name + topic_name

bool ForumCommsImpl::publishPost(const std::string &forum,
                                 const std::string &topic,
                                 const std::string &content,
                                 const std::string &author_id)
{
    // TODO:
    //   auto payload = forum_msgcodec::encode(forum, topic, content, author_id);
    //   auto addr    = forum_msgcodec::topicAddress(forum, topic);
    //   logos_delivery::publish(addr, payload);
    //
    // Stub: echo back locally so the UI receives the post immediately.
    postReceived(forum, topic, content, author_id);
    return true;
}

bool ForumCommsImpl::subscribeToForum(const std::string &forum)
{
    // TODO:
    //   auto addr = forum_msgcodec::forumAddress(forum);
    //   logos_delivery::subscribe(addr, [this, forum](auto &msg) {
    //       auto [f, t, c, a] = forum_msgcodec::decode(msg.payload);
    //       postReceived(f, t, c, a);
    //   });
    (void)forum;
    return true;
}

bool ForumCommsImpl::unsubscribeFromForum(const std::string &forum)
{
    // TODO: logos_delivery::unsubscribe(forum_msgcodec::forumAddress(forum))
    (void)forum;
    return true;
}

bool ForumCommsImpl::subscribeTopic(const std::string &forum, const std::string &topic)
{
    // TODO:
    //   auto addr = forum_msgcodec::topicAddress(forum, topic);
    //   logos_delivery::subscribe(addr, [this](auto &msg) {
    //       auto [f, t, c, a] = forum_msgcodec::decode(msg.payload);
    //       postReceived(f, t, c, a);
    //   });
    (void)forum;
    (void)topic;
    return true;
}

bool ForumCommsImpl::unsubscribeTopic(const std::string &forum, const std::string &topic)
{
    // TODO: logos_delivery::unsubscribe(forum_msgcodec::topicAddress(forum, topic))
    (void)forum;
    (void)topic;
    return true;
}

std::string ForumCommsImpl::getIdentity()
{
    if (!identity_.empty())
        return identity_;

    // TODO:
    //   identity_ = logos_delivery::localIdentity();  // returns public key
    //   identityReady(identity_);
    return identity_;
}
