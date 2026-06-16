{
  description = "Forum Comms module — delivery layer for decentralised forum posts";

  inputs = {
    logos-module-builder.url = "github:logos-co/logos-module-builder";
    forum_msgcodec.url = "github:lobsterscollide/logos-forum-msgcodec";
  };

  outputs = inputs@{ logos-module-builder, ... }:
    logos-module-builder.lib.mkLogosModule {
      src = ./.;
      configFile = ./metadata.json;
      flakeInputs = inputs;
    };
}
