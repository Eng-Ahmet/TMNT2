# The Ember Court

The optional solo challenge opens after area 02. Change GauntletGate in [TrainingProgress.hpp](../../../../src/Game/Component/GameMain/TrainingProgress.hpp) and rebuild to change this milestone. Choose CPU and press S at arena selection. Review the portrait lineup, press F to enter or Escape to cancel. A matching identity is skipped. The final choice awards Leather Head, Ultimate Ninja or Ultimate Shredder for the current training session. The normal permanent awards still derive from story progress.

[TrainingCourt.inl](../../../../src/Game/Component/GameMain/TrainingCourt.inl) draws the circular floor, inlays, posts, skyline, lantern galleries and opponent banners. The court uses the Battle Nexus stage for initialization, world services, music routing and underlying effects. Its replacement character collision plane has a radius of 17 world units. The formation consists of twelve portrait cards and banners. Only the current pair has live rigs. Later rounds increase damage and shorten reaction delay. Each win reloads both players with full HP. Escape stops the ladder and restores the previous arena and opponent.

The isolated wave replay opened the gate in memory, forced a KO in each of 12 rounds and returned to the reward screen. Natural completion, difficulty balance, arena-edge projectiles and the full set of possible player choices need further testing.
