---
id: task-615-homing-smg-no-overkill
description: "Global task: homing SMG no overkill: no bullet on a locked robot its bullets in flight already kill; salvo ends early when all are doomed."
parent: tasks-done-index
kind: task
status: done
---
# Homing SMG: no overkill, no bullet on a robot its bullets already kill

- request: Grenade, fait la passer à 50, qu'à 1 munition, recharge 2.5 sec. Cela se lance automatiquement comme le lance grenade. Il faudrait lorsqu'on a une arme de visée comme ça, qu'on ait une zone au sol ( le long de la ligne d'AIM pour indiquer où ça va attérir ). La zone au sol peut aller plus loin que la portée, sera bloqué par les murs comme le AIM laser, mais les munitions seront bridés par leur propre portées. Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1 accepted.
Shotgun 3 munitions
Carabine damage 45 et portée 2000
Homing SMG ne doit pas tirer sur un robot si on sait qu'un autre verrouillage va tuer le robot ( pas d'overkill ). (Owner 2026-11-27, one message; split by the Planner into one global per point: shotgun task-611 and carbine task-612 are réglage globals, grenade auto task-613, ground aim zone task-614, homing SMG no overkill task-615.) This global: the homing SMG point ("Homing SMG ne doit pas tirer sur un robot si on sait qu'un autre verrouillage va tuer le robot ( pas d'overkill ).").
- goal: No homing SMG bullet is fired at a robot that the SMG bullets already on their way will kill; those bullets go to the next locked robot that is not doomed, and the salvo ends early when none is left.
- acceptance: A1 Before each bullet a locked robot is doomed when the non-crit damage of its SMG bullets in flight reaches its remaining health (shield included); a doomed robot gets no new bullet. A2 The bullet goes to the next non-doomed locked robot in the round-robin; when every target is doomed the salvo ends early and the next lock starts as after a full salvo. A3 A bullet lost on rock or at the end of its lifetime frees its commitment. A4 Lock rules unchanged (5 nearest, order fixed at lock end, retarget on a death from another source, with the doomed check). A5 Tests the change breaks are updated and pass; no new test is added. A6 One -game run where a salvo on weak robots shows fewer bullets on a robot than the round-robin would give and no bullet fired at an already doomed robot (log or frames).
- gdd_check: Read: homing-smg. No conflict: the round-robin, lock and retarget rules stay; no_overkill is added as a new line (edit). Values used: Damage 12 per bullet, 15 bullets, 5 targets (CSV). No open value. Crit is ignored in the estimate (a crit only kills sooner).
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T18:00:52Z
- waiting_for: none
- executor_tokens: input 80, cache write 108711, cache read 3376017, output 24481
- executor_usage: runs 1, turns 40, context start 17k peak 122k, resumes 0, 6 min, units 0.60 M, USD 1.71
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. sys-weapons ARRHomingSmg entry: NextSlot round-robin, IsDoomed / GetCommittedDamage / GetRemainingHealth, InFlightBullets, ARRHomingBullet::GetCommittedTarget, early end (Ammo 0, reload = next lock), FindReplacement(bSkipDoomed), LogRRHomingSmg (commit a1a17169c). homing-smg gdd no_overkill line (applied at confirmation) matches what shipped; bp-homing-smg unchanged (no Blueprint touched). Lint clean.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Règle : avant chaque balle, un robot est condamné si les dégâts déjà engagés sur lui (balles de la mitraillette en vol, dégâts sans critique, améliorations comprises) atteignent ses PV restants (bouclier compris) ; il ne reçoit plus de balle, elle va au robot verrouillé suivant non condamné ; si tous sont condamnés, la salve s'arrête (balles restantes non tirées, le verrouillage suivant démarre normalement). Une balle perdue sur la roche libère son engagement. Seules les balles de la mitraillette comptent, pas les autres armes. Le reciblage à la mort reste, avec ce même test. Default: oui.

## Subtasks
1. task-615-01-no-overkill (vault/reference/tasks/task-615-homing-smg-no-overkill/task-615-01-no-overkill.md) — cpp: Committed-damage check before each homing SMG bullet
2. task-615-02-capture (vault/reference/tasks/task-615-homing-smg-no-overkill/task-615-02-capture.md) — capture: One -game run checking the salvo spreads without overkill
3. task-615-03-doc (vault/reference/tasks/task-615-homing-smg-no-overkill/task-615-03-doc.md) — doc: Doc of the no-overkill rule

## Relations
- [[tasks-done-index]] — parent index.
- [[task-615-01-no-overkill]] — step 1, cpp.
- [[task-615-02-capture]] — step 2, capture.
- [[task-615-03-doc]] — step 3, doc.
