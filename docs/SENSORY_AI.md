# Sensory enemy prototype

ASinoMudoSensoryEnemy is an event-driven prototype. It has patrol, investigate, alert, pursue and return states, requests paths through Unreal AAIController, and receives only registered acoustic stimuli. It has no sight perception or visual target acquisition. Player distance changes its noncritical actor tick interval from the far cadence to the near cadence.

Enemy defeat is stored by stable EnemyId in USinoMudoProgressionComponent and serialized by checkpoint schema version 3. Existing schema-2 saves are treated as invalid and will use the valid backup if one exists; otherwise a new checkpoint is required. This is an intentional schema bump, not a transparent migration.

Patrol points must be authored in the level. This C++ state machine does not yet depend on a Behavior Tree asset or Blackboard; it uses direct AIController path requests. A valid NavMesh is required for path following. No Unreal compile or runtime AI test is claimed.
