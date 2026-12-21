# Changelog

## [0.25.2] - 2026-12-21

### 🐛 Bug Fixes

* guard missing embedding environment variables (#369) by @philippedev101 in #369

* preserve full-width u32 and signed s64 values across embedding calls (#365) by @philippedev101 in #365


### 🧪 Testing

* add test for crypto.subtle (#361) by @draco2003 in #361


### Other Changes

* *(other changes)* install git-cliff from a prebuilt binary (#372) by @vados-cosmonic in #372



## New Contributors
* @draco2003 made their first contribution in [#361](https://github.com/bytecodealliance/ComponentizeJS/pull/361)


## [0.25.1] - 2026-12-19

### 🐛 Bug Fixes

* encode with jco-transpile and skip jco's 0.2.12 adapters (#370) by @vados-cosmonic in #370




## [0.25.0] - 2026-12-01

### 🐛 Bug Fixes

* *(splicer)* only stub preview1 random_get when random is disabled (#367) by @cadivus in #367


### ⚙️ Miscellaneous Tasks

* upgrade vitest to 5.1.2 to resolve dev dependency advisories (#364) by @philippedev101 in #364



## New Contributors
* @philippedev101 made their first contribution in [#364](https://github.com/bytecodealliance/ComponentizeJS/pull/364)
* @cadivus made their first contribution in [#367](https://github.com/bytecodealliance/ComponentizeJS/pull/367)


## [0.24.0] - 2026-11-25

### 🐛 Bug Fixes

* emit bindings for imported resources without methods (#357) by @carsonfarmer in #357

* lock js-component-bindgen version (#358) by @andreiltd in #358


### ⚡ Performance

* reuse splicer instances by fs scope (#359) by @andreiltd in #359


### ⚙️ Miscellaneous Tasks

* *(deps)* bump oxc-parser (#360) by @andreiltd in #360


### Other Changes

* *(other changes)* Add NightMonkey support. (#356) by @cfallin in #356



## New Contributors
* @cfallin made their first contribution in [#356](https://github.com/bytecodealliance/ComponentizeJS/pull/356)
* @carsonfarmer made their first contribution in [#357](https://github.com/bytecodealliance/ComponentizeJS/pull/357)


## [0.23.0] - 2026-09-21

### 🐛 Bug Fixes

* use STARLINGMONKEY_SRC variable in include_directories (#348) by @cuban-goats in #348


### Other Changes

* *(other changes)* bump js-component-bindgen crate (#353) by @andreiltd in #353

* *(other changes)* bump weval to v0.5.0 (#352) by @walf443 in #352



## New Contributors
* @walf443 made their first contribution in [#352](https://github.com/bytecodealliance/ComponentizeJS/pull/352)
* @cuban-goats made their first contribution in [#348](https://github.com/bytecodealliance/ComponentizeJS/pull/348)


## [0.22.0] - 2026-07-31

### 🚀 Features

* *(splicer)* add destructor metadata (#345) by @vados-cosmonic in #345


### ⚙️ Miscellaneous Tasks

* add removal of cmake artifacts to make clean (#338) by @vados-cosmonic in #338




## [0.21.0] - 2026-05-20

### 🐛 Bug Fixes

* improve weval and wizer error reporting (#333) by @andreiltd in #333


### ⚙️ Miscellaneous Tasks

* *(deps)* update js-component-bindgen (#337) by @vados-cosmonic in #337




## [0.21.0-rc.0] - 2026-05-19

### 🐛 Bug Fixes

* improve weval and wizer error reporting (#333) by @andreiltd in #333


### ⚙️ Miscellaneous Tasks

* *(deps)* update js-component-bindgen (#337) by @vados-cosmonic in #337




## [0.20.0] - 2026-04-14

### 🚀 Features

* *(ci)* enable trusted publishing (#328) by @vados-cosmonic in #328

* support easy use of custom wizer bin (#323) by @vados-cosmonic in #323


### 🐛 Bug Fixes

* use-after-free in cabi_realloc free_list on repeated export calls (#319) by @chaynabors in #319


### ⚙️ Miscellaneous Tasks

* update codeowners (#326) by @vados-cosmonic in #326


### Other Changes

* *(other changes)* Update StarlingMonkey (#325) by @andreiltd in #325



## New Contributors
* @chaynabors made their first contribution in [#319](https://github.com/bytecodealliance/ComponentizeJS/pull/319)


## [0.20.0-rc.0] - 2026-04-13

### 🐛 Bug Fixes

* use-after-free in cabi_realloc free_list on repeated export calls (#319) by @chaynabors in #319


### Other Changes

* *(other changes)* Update StarlingMonkey (#325) by @andreiltd in #325



## New Contributors
* @chaynabors made their first contribution in [#319](https://github.com/bytecodealliance/ComponentizeJS/pull/319)


## [0.19.4-rc.1] - 2026-03-10

### 🚀 Features

* *(ci)* enable trusted publishing (#328) by @vados-cosmonic in #328




## [0.19.4-rc.0] - 2026-03-10

### 🚀 Features

* support easy use of custom wizer bin (#323) by @vados-cosmonic in #323


### ⚙️ Miscellaneous Tasks

* update codeowners (#326) by @vados-cosmonic in #326




## [0.19.3] - 2025-10-27

### 🐛 Bug Fixes

* move jco dependency back to active (#315) by @vados-cosmonic in #315

* *(ci)* miscellaneous improvements to CI and tests (#310) by @vados-cosmonic in #310

* duplicated function names for same interfaces and export (#306) by @SanderVanRiessen in #306


### Other Changes

* *(other changes)* Updated orca_wasm into wirm latest version (#300) by @EngoDev in #300



## New Contributors
* @EngoDev made their first contribution in [#300](https://github.com/bytecodealliance/ComponentizeJS/pull/300)
* @SanderVanRiessen made their first contribution in [#306](https://github.com/bytecodealliance/ComponentizeJS/pull/306)


## [0.19.2] - 2025-10-17

### 🚀 Features

* Update StarlingMonkey to v0.2.1 (#311) by @tschneidereit in #311


### 🐛 Bug Fixes

* *(ci)* test runs on windows runner (#308) by @vados-cosmonic in #308

* separate folder component path use (#299) by @vados-cosmonic in #299

* remove shell setting for wizer call (#303) by @vados-cosmonic in #303

* *(ci)* temporarily downgrade windows runners from latest to 2022 (#302) by @vados-cosmonic in #302




## [0.19.1] - 2025-09-16

### 🐛 Bug Fixes

* *(ci)* set latest release when creating GH release (#294) by @vados-cosmonic in #294


### Other Changes

* *(other changes)* Fix memory leak in call() retptr allocation (#295) by @ludfjig in #295



## New Contributors
* @ludfjig made their first contribution in [#295](https://github.com/bytecodealliance/ComponentizeJS/pull/295)


## [0.19.0] - 2025-09-08

### 🐛 Bug Fixes

* *(ops)* add catch-all for non-conventional commits (#290) by @vados-cosmonic in #290

* *(tests)* race condition with server random port (#288) by @vados-cosmonic in #288


### Other Changes

* *(other changes)* Update starlingmonkey to 0.2.0 (#285) by @karthik2804 in #285




## [0.18.5] - 2025-08-28

### 🚀 Features

* *(tests)* replace mocha with vitest (#277) by @vados-cosmonic in #277


### 🐛 Bug Fixes

* *(docs)* Fix typo (#280) by @Mishra-Suraj in #280


### 🚜 Refactor

* *(tests)* split up test suites, update docs (#278) by @vados-cosmonic in #278


### ⚙️ Miscellaneous Tasks

* *(deps)* update wizer to ^10.0.0 (#283) by @vados-cosmonic in #283



## New Contributors
* @Mishra-Suraj made their first contribution in [#280](https://github.com/bytecodealliance/ComponentizeJS/pull/280)


## [0.18.4] - 2025-07-23

### 🚀 Features

* update weval to v0.3.4 (#267) by @vados-cosmonic in #267


### 🐛 Bug Fixes

* logic for stubbing outgoing http and fetch-event (#268) by @vados-cosmonic in #268

* reuse feature list for CLI, add 'fetch-event' (#269) by @vados-cosmonic in #269

* remove log during realloc (#273) by @vados-cosmonic in #273

* *(tests)* responseOutparam usage (#271) by @vados-cosmonic in #271

* *(ci)* release changelog generation (#263) by @vados-cosmonic in #263

* *(ci)* create rc releases as prerelease (#264) by @vados-cosmonic in #264


### 🚜 Refactor

* 'features' -> 'feature' in WIT & Rust component (#270) by @vados-cosmonic in #270

* *(tests)* refactor expected globals test (#262) by @vados-cosmonic in #262


### ⚙️ Miscellaneous Tasks

* update StarlingMonkey to commit 1f6f81f (#260) by @vados-cosmonic in #260

* *(docs)* add comments to API type in README (#261) by @vados-cosmonic in #261




## [0.18.4-rc.1] - 2025-07-22

### 🚀 Features

* update weval to v0.3.4 (#267) by @vados-cosmonic in #267


### 🐛 Bug Fixes

* logic for stubbing outgoing http and fetch-event (#268) by @vados-cosmonic in #268

* reuse feature list for CLI, add 'fetch-event' (#269) by @vados-cosmonic in #269

* remove log during realloc (#273) by @vados-cosmonic in #273

* *(tests)* responseOutparam usage (#271) by @vados-cosmonic in #271


### 🚜 Refactor

* 'features' -> 'feature' in WIT & Rust component (#270) by @vados-cosmonic in #270




## [0.18.4-rc.0] - 2025-07-21

## Important Updates

This release contains an update to [StarlingMonkey][sm], the engine that powers `componentize-js`.
Important new features and bugfixes from StarlingMonkey relevant to `componentize-js` that are
pulled in by this update are listed below:

- Implement `EventTarget` and `Event` builtin ([#220](https://github.com/bytecodealliance/StarlingMonkey/pull/220))
- Add support for two-argument `has` and `delete` in `URLSearchParams` ([#236](https://github.com/bytecodealliance/StarlingMonkey/pull/236)) 

[sm]: https://github.com/bytecodealliance/StarlingMonkey

### 🐛 Bug Fixes

* *(ci)* release changelog generation (#263) by @vados-cosmonic in #263

* *(ci)* create rc releases as prerelease (#264) by @vados-cosmonic in #264


### 🚜 Refactor

* *(tests)* refactor expected globals test (#262) by @vados-cosmonic in #262


### ⚙️ Miscellaneous Tasks

* update StarlingMonkey to commit 1f6f81f (#260) by @vados-cosmonic in #260

* *(docs)* add comments to API type in README (#261) by @vados-cosmonic in #261




## [0.18.3] - 2025-07-16

### 🚀 Features

* *(ci)* add release automation (#226) by @vados-cosmonic in #226

### 🐛 Bug Fixes

* allow for use of both manual & fetchEvent based HTTP (#247) by @vados-cosmonic in #247

* makefile dep for splicer component (#251) by @vados-cosmonic in #251

* add repository.url to package.json (#243) by @vados-cosmonic in #243

* (ci) npm release artifact (#241) by @vados-cosmonic in #241

* (ci) NPM public access release (#239) by @vados-cosmonic in #239

* (ci) remove packages prefix (#232) by @vados-cosmonic in #232

* (ci) remove if for JS projects (#231) by @vados-cosmonic in #231

* (ops) add CHANGELOG.md (#229) by @vados-cosmonic in #229

* do not skip wasi:http export processing (#218) by @vados-cosmonic in #218

* (ci) use a local test server for fetch test (#207) by @vados-cosmonic in #207

### 🚜 Refactor

* splicer WIT and generated bindings (#252) by @vados-cosmonic in #252

* componentize code (#203) by @vados-cosmonic in #203

* (splicer) add explicit error for invalid WIT source (#219) by @vados-cosmonic in #219

### ⚙️ Miscellaneous Tasks

* *(ci)* add clippy (#248) by @vados-cosmonic in #248

* add CHANGELOG.md (#227) by @vados-cosmonic in #227

* (deps) update upstream wasm deps to *.227.1 (#204) by @vados-cosmonic in #204


## [0.18.3-rc.6] - 2025-07-14

### 🐛 Bug Fixes

* allow for use of both manual & fetchEvent based HTTP (#247) by @vados-cosmonic in #247

* makefile dep for splicer component (#251) by @vados-cosmonic in #251


### 🚜 Refactor

* splicer WIT and generated bindings (#252) by @vados-cosmonic in #252


### ⚙️ Miscellaneous Tasks

* *(ci)* add clippy (#248) by @vados-cosmonic in #248




## [0.18.3-rc.5] - 2025-07-08

### 🐛 Bug Fixes

* add repository.url to package.json (#243) by @vados-cosmonic in #243




## [0.18.3-rc.4] - 2025-07-08

### 🐛 Bug Fixes

* *(ci)* npm release artifact (#241) by @vados-cosmonic in #241




## [0.18.3-rc.3] - 2025-07-07

### 🐛 Bug Fixes

* *(ci)* NPM public access release (#239) by @vados-cosmonic in #239




## [0.18.3-rc.2] - 2025-07-07



## [0.18.3-rc.1] - 2025-06-30

### 🐛 Bug Fixes

* *(ci)* remove packages prefix (#232) by @vados-cosmonic in #232

* *(ci)* remove if for JS projects (#231) by @vados-cosmonic in #231




## [0.18.3-rc.0] - 2025-06-27

### 🚀 Features

* *(ci)* add release automation (#226) by @vados-cosmonic in #226


### 🐛 Bug Fixes

* *(ops)* add CHANGELOG.md (#229) by @vados-cosmonic in #229

* do not skip wasi:http export processing (#218) by @vados-cosmonic in #218

* *(ci)* use a local test server for fetch test (#207) by @vados-cosmonic in #207


### 🚜 Refactor

* componentize code (#203) by @vados-cosmonic in #203

* *(splicer)* add explicit error for invalid WIT source (#219) by @vados-cosmonic in #219


### ⚙️ Miscellaneous Tasks

* add CHANGELOG.md (#227) by @vados-cosmonic in #227

* *(deps)* update upstream wasm deps to *.227.1 (#204) by @vados-cosmonic in #204


## [0.18.2] - 2025-04-09
