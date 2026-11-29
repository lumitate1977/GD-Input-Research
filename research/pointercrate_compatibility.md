# Competitive integrity and Pointercrate review

## Policy
The project may explore novel methods that are not yet explicitly addressed by Pointercrate. However, research status is not approval. Never describe a technique as Pointercrate-legal unless the current official rules clearly support that conclusion or the Pointercrate team has confirmed it.

## Review process for a proposed technique
1. Describe the exact hardware, firmware, software, and configuration.
2. Explain whether it changes only measurement/observation or also changes input delivery/timing.
3. Confirm that every game input corresponds to a genuine physical player action.
4. Confirm that no input is generated, replayed, reordered, selectively filtered, buffered, or delayed.
5. Confirm that vanilla physics, collision, movement, and game state are unchanged.
6. Publish reproducible tests and disclose limitations.
7. Ask Pointercrate for a ruling before using an uncertain method for a record submission.

## Official starting points
- Eligibility guidelines: https://www.pointercrate.com/guidelines/eligibility/
- Records guidelines: https://pointercrate.com/guidelines/records/
- Guidelines index: https://www.pointercrate.com/guidelines/

Rules can change. Re-check the current wording at the time of any experiment or submission.

## Project's conservative default
Measurement-only tools are the starting point. Any technique that changes when the game receives or applies an input is treated as a separate proposal, even if it claims to preserve physics. No approval is implied.
