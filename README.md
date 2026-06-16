# logos-forum-comms

The delivery layer for a decentralised forum built on the [Logos](https://logos.co) stack. This is a `core` Logos module that sits between the forum app logic and `logos-delivery`, routing posts and topic subscriptions across the network.

## What this is

`forum_comms` is the lowest module in the forum stack. It owns the network boundary:

- Accepts publish/subscribe calls from `forum_app`
- Forwards them to `logos-delivery` (stubbed — see below)
- Fires `postReceived` events when messages arrive from the network
- Exposes the local node identity from `logos-delivery`

## Current state

The `logos-delivery` C++ SDK is not yet publicly available. The stub implementation echoes published posts back locally so the full three-module stack is testable in Basecamp without a live peer. The `TODO` comments in `forum_comms_impl.cpp` mark the exact call sites to wire once the SDK ships.

## Architecture

```
logos-forum  (QML UI module)
    ↓ QtRemoteObjects IPC
logos-forum-app  (forum_app — business logic)
    ↓ Logos IPC
logos-forum-comms  (forum_comms — this repo)
    ↓ logos-delivery SDK  ← stub until SDK is available
logos-delivery  (ships in Basecamp)
    ↓ Network
```

## IPC interface

```cpp
// Outbound calls
void publishPost(topic, content, sender_id)
void subscribeTopic(topic)
void unsubscribeTopic(topic)
std::string getIdentity()

// Events (inbound from network)
logos_events:
    void postReceived(topic, content, sender_id)
    void identityReady(identity)
```

## Building

Requires [logos-module-builder](https://github.com/logos-co/logos-module-builder) and Nix with flakes enabled.

```bash
nix build
```

## Structure

```
logos-forum-comms/
├── flake.nix
├── metadata.json
├── CMakeLists.txt
└── src/
    ├── forum_comms_impl.h
    └── forum_comms_impl.cpp
```

## References

- [logos-module-builder](https://github.com/logos-co/logos-module-builder)
- [logos-forum-app](https://github.com/lobsterscollide/logos-forum-app) — depends on this module
- [logos-forum](https://github.com/lobsterscollide/logos-forum) — UI module
- [forum-sample-app](https://github.com/logos-co/forum-sample-app) — Logos reference architecture
