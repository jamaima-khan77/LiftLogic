# LiftLogic — 9 PR Delivery Plan

This plan divides LiftLogic into **9 pull requests, 3 per team member**. Each PR should be small, testable, and committed by the owning member from their own GitHub account.

## Team Ownership

- **Asad Jehan Zeb (09-131262-021)** — Core model, dispatch, integration
- **Jamaima Khan (09-131262-033)** — Input/generation, simulation engine, what-if
- **Abdullah Wajid (09-131262-007)** — Metrics, comparison, file handling, tests/docs

## PR Breakdown

| PR | Owner | Suggested branch | Scope | Main deliverables | Acceptance criteria |
|---:|---|---|---|---|---|
| 1 | Asad | `asad/pr1-project-scaffold` | Project scaffold & core model | README, ABOUT, .gitignore, docs plan, core structs, floor helpers, menu skeleton | Project compiles; docs clearly describe problem/team/plan |
| 2 | Jamaima | `jamaima/pr2-request-input-validation` | Manual request input & validation | Request entry UI, floor/time parsing, validation rules, request storage array | Invalid floors/times rejected; valid requests stored correctly |
| 3 | Abdullah | `abdullah/pr3-results-formatting` | Metrics & output formatting | `SimulationResult` fields/population, metrics helpers, formatted table output | Mock results compute and render clearly |
| 4 | Asad | `asad/pr4-dispatch-strategies` | Dispatch strategies | Round-robin, Distance-only, LiftLogic heuristic, pickup estimate, pointer-based selection | Strategy assigns expected elevator for test cases; ties handled |
| 5 | Jamaima | `jamaima/pr5-simulation-engine` | Simulation engine & shaft view | Arrival-order processing, elevator state updates, wait/movement tracking, text shaft/status display | Sample requests simulate end-to-end with visible status |
| 6 | Abdullah | `abdullah/pr6-comparison-reporting` | Strategy comparison | Run same request set through all strategies, avg/max wait, movement, served, comparison table | Comparison uses identical input and prints fair metrics |
| 7 | Asad | `asad/pr7-integration-menu-flow` | Integration & menu flow | Wire menu options, strategy selection, cleanup/lifecycle, integration fixes | All implemented menu paths run without crash/leak |
| 8 | Jamaima | `jamaima/pr8-random-whatif` | Random generation & what-if | Fixed-seed generator, random/morning peak/class changeover patterns, 1/2/3 elevator what-if mode | Same seed reproduces output; what-if compares elevator counts |
| 9 | Abdullah | `abdullah/pr9-file-tests-docs` | File handling, tests, polish | Save/load report files, edge-case tests, sample output/mockups, README/ABOUT alignment | Reports persist/load; docs match final behavior |

## PR Workflow Rules

- **Branch per PR** from latest `main`.
- **One logical change set** per PR.
- **Clear commit messages** (example: `Add floor validation helpers`).
- **PR description must include:** summary, how to test, sample output/screenshot (if UI/output changed), and C++ concepts used.
- **Review before merge:** at least one teammate reviews.
- **No big-bang final commit:** commit history should show steady contribution.

## Suggested Merge Order

1. PR 1 (foundation)
2. PR 2 and PR 3 (can proceed after PR 1 interfaces are stable)
3. PR 4, PR 5, PR 6 (core behavior; coordinate interfaces)
4. PR 7 (integration)
5. PR 8 and PR 9 (final features, tests, docs)

## Definition of Done (for every PR)

- Code compiles with no new warnings/errors on the agreed compiler command.
- Feature works for the PR scope.
- No unrelated files changed.
- README/docs updated if behavior or run steps changed.
- Owner can explain the PR in viva (data structures, logic, tradeoffs).
