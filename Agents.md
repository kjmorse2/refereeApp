## RefereeApp Agent Notes

### 0) Mission and task framing (explicit objectives)

- **High-level mission:** Help integrate SoccerFieldLib into RefereeApp so learners can understand soccer refereeing rules through explanations and questions augmented with scenario visuals.
- **Primary objective for edits:** Slot in SoccerFieldLib-based visuals where needed on explanation and question screens while preserving existing app behavior and progression logic.
- **Product learning flow:**
  - RefereeApp course model contains modules.
  - Modules contain topics.
  - Topics contain explanation steps and questions.
  - Users must answer questions correctly to pass topics and unlock progression.
- **Implementation priority:** Existing application functionality is mostly already in place; changes should be targeted and minimal, centered on visual scenario integration rather than broad feature redesign.

### 0.1) Baseline technical specs for this workspace

- Language and framework baseline: C++17 with Qt Widgets.
- Build ecosystem baseline: qmake6-generated projects and Makefile-based build outputs.
- Relevant projects in this repo:
  - `RefereeApp` (main learning app)
  - `SoccerFieldLib` (field simulation/rendering library)
  - `FieldTestingApp` (scene testing/reference harness for visual JSON scenarios)

### 1) High-level overview of important ideas

- **Architecture pattern:** The app is a Qt Widgets application with a simple model/view split:
  - `model/` owns course content and quiz logic (`Course -> Module -> Topic -> Explanation/Question`).
  - `view/` owns screens and user interaction (`StartScreen`, module/topic overviews, explanation/question screens).
- **Navigation model:** `MainWindow` creates a single `QStackedWidget` and pre-instantiates all screens up front. It then switches current widget based on emitted signals.
- **Data source:** Course content is loaded from `:/course.json` (Qt resource), not from disk paths. `Course(":/course.json")` recursively builds model objects.
- **Signal-driven behavior:** Screen interactions generally emit signals to request transitions; model objects emit signals back for answer validity and completion state.
- **Current implementation state:** The soccer field model (`model/soccerfield.*`) exists, but `view/SoccerFieldWidget::paintEvent` is currently empty; visual play rendering is a scaffold, not a finished feature.

### 1.1) SoccerFieldLib context that matters for RefereeApp

- **Library role:** `SoccerFieldLib` provides a production-ready `SoccerFieldWidget` renderer plus `SoccerFieldModel` simulation state (Box2D-backed).
- **Important naming collision:** RefereeApp already has local files `view/soccerfieldwidget.*` with a placeholder widget class also named `SoccerFieldWidget`. Agents should keep in mind that there are two widgets with the same class name in different project folders.
- **Widget capabilities exposed by the library:**
  - Load complete scene JSON (`loadSceneFromJson(...)`, `loadSceneFromJsonObject(...)`)
  - Set orientation (`horizontal` / `vertical`) and focused viewport region (`focusRegionNormalized`)
  - Emit `replayRequested()` from a built-in replay button
  - Report `sceneSimulationDurationSeconds()` parsed from scene metadata
- **Model constraints from the library parser:**
  - `ball.position` is required
  - `players[]` entries are object-based and include team/number/position/velocity semantics
  - `boundaryMode` supports `contained` and `open`
  - invalid schema yields explicit parse/load errors
- **Rendering context:** The library draws a field background from `:/images/field.jpg` and overlays players + ball from model snapshots.
- **Replay context:** The widget exposes replay intent via `replayRequested`; runtime replay behavior depends on host app wiring (timer/reset/simulation control is host-side concern).

### 2) Agent-specific guidance for implementing a custom widget on Explanation/Question screens

#### Where to integrate

- **Explanation screen:** `view/explanationscreen.cpp`
  - Layout is a centered `QVBoxLayout` with heading, body label, and next button.
  - Explanations are page/slide based (`m_currentSlideIndex` into `Topic->Explanation`).
- **Question screen:** `view/questionscreen.cpp`
  - Three vertical regions: top question text, middle `SoccerFieldWidget`, bottom answer buttons + Next button.
  - Answer processing pipeline:
    1. User clicks Team 1/2 button
    2. Screen emits `answerChoiceSelected(currentQuestionIndex, answerChoiceIndex)`
    3. `Topic::checkAnswerChoice` validates answer
    4. `Topic` emits `answerValidityChecked(bool)`
    5. Screen flashes button and reveals Next

#### External visual scenario repository context

- Preconfigured visual scenarios are currently stored outside RefereeApp under:
  - `FieldTestingApp/json_visuals`
- Directory layout is topic-partitioned:
  - `Topic1` through `Topic6`
  - each topic folder contains:
    - `Explinations/`
    - `Questions/`
- These JSON files are structured as scene definitions compatible with SoccerFieldLib loading APIs (ball, players, view, simulation duration, boundary mode).
- The folder name spelling is `Explinations` in the existing tree (not `Explanations`).
- Source prompt materials may refer to `Explanations`; in this repository tree the folder name currently present is `Explinations`.

#### Safe extension strategy

- Prefer **composing** a custom widget into the existing layouts rather than replacing navigation/state logic.
- Keep `Topic*` as the canonical data source for explanation/question state to avoid desynchronizing indices.
- If your widget needs per-question visuals, update it in the same places where question text is updated:
  - Constructor initial load (`question 0`)
  - `onNextClicked()` when incrementing question index
- Keep signal contracts intact (`explanationsFinished(int)`, `questionsFinished(int)`, `backRequested()`), because `MainWindow` relies on them for stack navigation.
- If adding answer options beyond Team 1/Team 2, update both `QuestionScreen` button UI and `Topic::checkAnswerChoice` call sites accordingly.
- Visual scenario selection context should be considered independent from answer correctness logic; current correctness is still handled by `Topic`/`Question`.

#### Existing pitfalls to account for

- In both explanation/question screens, a back button is created and connected but not currently inserted into the visible layout; if your custom widget modifies top layout regions, verify back navigation remains visible and reachable.
- `MainWindow` computes topic offsets manually when switching explanation/question screens. Do not reorder screen vectors without updating offset logic.
- RefereeApp’s local `SoccerFieldWidget` is currently a placeholder and does not render; SoccerFieldLib’s widget has full rendering + replay signal behavior.
- Replay behavior in the library is exposed as a UI signal (`replayRequested`) and is not self-driving by default.

### 3) How JSON is used in the project

#### Load path and ownership

- JSON file: `course.json`, embedded via `course.qrc`.
- Entry point: `Course(const QString& jsonFilePath)` reads raw JSON, expects a top-level `course` object, then parses modules.
- Object construction chain:
  1. `Course` parses `course.modules[]` into `Module`
  2. `Module` parses `topics[]` into `Topic`
  3. `Topic` parses:
     - `title` (string)
     - `explanations` (array of strings)
     - `questions` (array of objects expected by parser)

#### Effective schema expected by parser

For each topic question, parser expects:

- `question`: string
- `answers`: array of strings
- `correctAnswer`: integer index into `answers`

Example shape:

```json
{
  "question": "Who touched the ball last?",
  "answers": ["Team 1", "Team 2"],
  "correctAnswer": 1
}
```

#### Important mismatch in current data

- Current `course.json` includes at least one topic whose `questions` array contains a plain string instead of question objects.
- Parser code (`Topic` constructor) treats each entry as an object; a string entry becomes an empty object and yields a blank question with no answers.
- If an agent is implementing custom question widgets, it should either:
  - normalize `course.json` to the expected object schema, or
  - add defensive parsing/validation before constructing `Question` objects.

### 3.1) SoccerFieldLib scene JSON contract (used by json_visuals)

- The visual scenario JSON set under `FieldTestingApp/json_visuals` follows the SoccerFieldLib scene format rather than the `course.json` teaching-content format.
- Typical top-level scene fields include:
  - `ball` (object)
  - `players` (array)
  - `boundaryMode` (`open` / `contained`)
  - `simulationDurationSeconds` (positive number)
  - `view` object (`orientation`, `focusRegionNormalized`)
  - optional metadata such as `windowTitle`
- `view.orientation` is parsed as string (`horizontal` or `vertical`).
- `view.focusRegionNormalized` is an object with numeric `x`, `y`, `width`, `height` in normalized field coordinates.
- Player identity data includes `team` and `number`; player number supports non-negative numeric values and goalkeeper shorthand (`"G"` / `"g"`).

### 4) General agent reference for this project

#### Build/tooling context

- The workspace is qmake-oriented (`*.pro`) and compiles with Qt Widgets + C++17.
- Generated Makefiles are expected in build directories (for example `build/Desktop-Debug` variants).
- `RefereeApp.pro` currently compiles its own Box2D copy and local view/model layers.
- `SoccerFieldLib.pro` builds the reusable widget/model library and ships field image resources through `images.qrc`.
- `FieldTestingApp.pro` functions as a practical reference app that already loads scene JSON and drives replay/timing behavior.

#### Integration boundaries (important for future agents)

- Maintain the existing MVC/course progression behavior in RefereeApp as the source of truth for lesson logic.
- Treat SoccerFieldLib as a rendering/simulation dependency, not a replacement for course/question domain logic.
- Keep clear separation between:
  - pedagogical content (`RefereeApp/course.json`)
  - field visual scenarios (`FieldTestingApp/json_visuals/...`)
- Prefer surgical changes that add visual context to explanation/question screens without changing unrelated navigation, scoring, or unlock behavior.

#### Useful repository context that is easy to miss

- There are duplicate concepts across projects (for example similarly named soccer field widget/model files), so verify includes and namespaces carefully.
- RefereeApp currently contains a placeholder in-project soccer field widget path, while SoccerFieldLib contains the functional scene loader and renderer.
- FieldTestingApp provides concrete examples of scene parsing assumptions and replay lifecycle handling that can inform RefereeApp integration decisions.

#### Practical quality bar for agent changes

- Changes should compile in the qmake6 workflow and respect existing Qt signal/slot contracts.
- New integration should fail safely when a scene JSON is missing/invalid (preserve UI stability and navigation).
- Visual integration should not block topic flow; inability to load a visual should degrade gracefully rather than breaking explanations/questions.

#### Practical guidance for agents touching JSON

- Treat JSON as **content/config**, not runtime mutable state.
- Keep model constructors tolerant to malformed/missing fields when adding new JSON fields.
- If you introduce visual metadata for custom widgets (e.g., positions, events, animation steps), add it under each question object and parse in `Topic` (or a dedicated visual model) rather than directly in view classes.
- Keep a clear separation between:
  - curriculum JSON (`RefereeApp/course.json`) for module/topic/question text logic
  - scene JSON (`FieldTestingApp/json_visuals/...`) for SoccerFieldLib visual playback state
