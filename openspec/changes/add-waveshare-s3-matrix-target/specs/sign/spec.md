# Spec Delta

## MODIFIED Requirements

### Requirement: Still signs only when short
With the `steady` or `pulse` effect, a sign SHALL stand still if it is no wider than 12 columns and no wider than the display: front and back on a ring, once and centered on a flat display. A wider sign SHALL scroll at the configured text speed.

#### Scenario: Short steady sign
- **WHEN** `ON` is shown with the steady effect on the ring
- **THEN** it stands still at the front and at the back

#### Scenario: Long steady sign
- **WHEN** `MEETING` (more than 12 columns) is shown with the steady effect
- **THEN** it scrolls

#### Scenario: Steady sign wider than the matrix
- **WHEN** `ON` (11 columns) is shown with the steady effect on the 8-column matrix
- **THEN** it scrolls

#### Scenario: Steady sign that fits the matrix
- **WHEN** `!` is shown with the pulse effect on the matrix
- **THEN** it stands still once, centered, and pulses
