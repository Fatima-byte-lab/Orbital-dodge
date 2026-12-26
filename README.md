# Orbital Dodge

Space-debris conjunction screening in C++.
CS2001 Data Structures, Fall 2026, FAST-NUCES Karachi. Instructor: Sir Qasim Keeryo.

Team: Sehrish Nadeem (lead), Kiran Saleem, Fatima Asif, Areeba Amin.

## What it does

Orbital Dodge reads a public satellite catalog (CelesTrak, TLE format), predicts where every object will be over a time window, and finds the pairs that pass dangerously close. It ranks them by risk, colours them GREEN, YELLOW or RED, and for a protected satellite in a RED event it searches for a safe avoidance burn.

Flow: load, predict, screen, refine, rank, store, connect, dodge, save.

1. Load and validate the catalog (length, line numbers, catalog number, check digit). Bad records are skipped and logged.
2. Predict positions with the SGP4 library (libsgp4). The window starts at the newest TLE epoch in the catalog.
3. Screen with a spatial hash (grid cells, chaining, rehashing), so only neighbouring objects are compared.
4. Refine each candidate pair to the exact closest approach with a binary search over time.
5. Score a simplified risk, classify GREEN / YELLOW / RED, and rank with a min-heap.
6. Store events in an AVL tree for time-window queries.
7. Build a graph of objects that came close. BFS shows how far debris could spread, DFS finds clusters.
8. For a protected satellite in a RED event, search burns with backtracking and reject burns that create a new close approach.
9. Write CSV and JSON files, and compare with a previous run (re-screening).

## Requirements

- Windows, VS Code, Git
- g++ with C++11 support (tested with the g++ 4.9.2 that comes with Dev-C++)
- Run every command from the main Orbital-dodge folder, not from inside `engine`

## First-time setup

```
git clone https://github.com/Fatima-byte-lab/Orbital-dodge.git
cd Orbital-dodge
.\buildsgp4.bat
```

`buildsgp4.bat` builds the SGP4 library once into `engine\libsgp4.a`. Run it again only if the files in `engine\third_party\libsgp4` change.

## How to run

```
.\build.bat                           real catalog (data\catalog_real.tle)
.\build.bat data\catalog_real.tle     real catalog, same as above
.\build.bat data\sample_catalog.txt   sample catalog (shows the burn search)
.\build.bat benchmark                 speed test, writes output\benchmark.csv and output\benchmark_sort.csv
```

In VS Code, press Ctrl+Shift+B for a menu: 1. Real data, 2. Sample data, 3. Benchmark. "Test current file" runs the test of the file you have open.

## How to test

```
.\test.bat risk       test one module (the name in test_NAME.cpp)
.\runall.bat          test all 22 modules
```

Each test prints PASS or FAIL. Test files are in `engine\tests`. They check one module at a time with answers we know, and the running program does not need them. The SGP4 test compares against the published Vallado verification values.

## Folders

| Folder | Content |
| --- | --- |
| `engine/include` | header files (.h) |
| `engine/src` | source files (.cpp), `main.cpp` runs the pipeline |
| `engine/tests` | one test program per module |
| `engine/third_party/libsgp4` | the SGP4 library (Apache 2.0), not changed |
| `data` | catalogs, `settings.txt`, and `sample/` (small example output files) |
| `output` | files written by a run (not committed) |
| `docs` | proposal, algorithm and work-plan guide, report |
| `unity` | placeholder for the 3D viewer (see Limitations) |

## Settings (`data/settings.txt`)

Each line must look like `name = number`, with no comments.

| Name | Meaning | Value |
| --- | --- | --- |
| `window_hours` | how far ahead we look | 24 |
| `time_step_seconds` | time between snapshots | 30 |
| `cell_size_km` | size of a screening cell | 300 |
| `miss_limit_km` | a pass closer than this is a close approach | 10 |
| `uncertainty_km` | assumed position uncertainty (risk formula) | 1 |
| `red_limit` | risk at or above this is RED | 0.0001 |
| `yellow_limit` | risk at or above this is YELLOW | 0.00001 |
| `lead_time_hours` | time an operator needs to plan a burn | 1 |

## Data

- `data/catalog_real.tle`: real CelesTrak records (307 objects). One station entry, the first 100 objects of each of three debris groups (Cosmos 2251, Iridium 33, Fengyun 1C), and the Pakistani satellites (PAKTES 1A, PRSS-1, PAKSAT-MM1, PRSC-EO1, PRSC-S1, PRSC-E03).
- `data/sample_catalog.txt`: a catalog we made on purpose (30 objects) with planned close approaches. It is test data, used to show the burn search.
- `data/stations.tle`: the raw station download. It is not used by the program.
- `data/sample/`: small hand-made example files in the output formats.
- Docked station modules (POISK, TIANHE, WENTIAN, MENGTIAN, SHENZHOU-23) are left out of the real catalog. They are joined to the station, so they are 0 km apart and gave about 2,800 false RED events.
- Protected satellites are found by name (PAKSAT, PRSS, PAKTES, PRSC).

Do not change `catalog_real.tle` or `settings.txt` without telling the team.

## Expected results

Real catalog (`.\build.bat data\catalog_real.tle`):

| Item | Value |
| --- | --- |
| Objects loaded / skipped | 307 / 0 |
| Window start | 2026-11-22 04:43:09 UTC (newest TLE epoch) |
| Time steps | 2,881 |
| Candidate pairs from the hash | 62,530 |
| Close approaches | 45 (3 RED, 3 YELLOW, 39 GREEN) |
| Burn search | not run: no protected satellite is in a close approach |

Sample catalog (`.\build.bat data\sample_catalog.txt`): 30 objects, 18 close approaches (3 RED, 3 YELLOW, 12 GREEN), and a safe burn is found for all 3 RED events.

Run times depend on the computer. The counts should be the same on every laptop.

## Output files (`output/`)

| File | Content |
| --- | --- |
| `objects.csv` | object_id, name, type, protected |
| `positions.csv` | object_id, t_seconds, x_km, y_km, z_km (protected objects and objects in events, every time step) |
| `events.csv` | event_id, t_seconds, object_a, object_b, miss_km, risk, level |
| `bfs_levels.csv` | root_object, object_id, level (debris spread) |
| `maneuvers.csv` | event_id, satellite_id, burn_t_seconds, dv_m_s, direction, new_miss_km, status (ACCEPTED or REJECTED) |
| `summary.json` | counts, run time and settings of the run |
| `log.txt` | skipped records and unusable objects |

Time is in seconds from the start of the window. Positions are in kilometres (TEME frame from SGP4).

## Reading the console output

The program prints the steps in order: objects loaded and skipped, window start, time steps, candidate pairs and close approaches, then a ranked table. Each line shows the rank, level, the two objects, the time, the miss distance in km, the risk, and "act before". "Act before" is the event time minus the lead time. A negative value means it was already too late to act inside the window.

To try re-screening, copy `output/events.csv` to `output/events_previous.csv` and run again. The program lists new, gone and changed events.

## Data structures used

| Topic | Where |
| --- | --- |
| Dynamic array, Rule of Three | `dynamic_array.h`, used everywhere |
| Hashing, chaining, rehashing | `spatial_hash` |
| Linked list | `linked_list.h` (hash chains) |
| Heap, priority queue | `min_heap.h` (ranking) |
| AVL tree | `avl_tree` (events by time) |
| Sorting | radix sort and merge sort in `sorting`, bubble, insertion and selection in `elementary_sorts` |
| Graph, BFS, DFS | `graph` (debris spread, clusters) |
| Recursion, backtracking | `avoidance` (burn search) |
| Binary search | `refine` (closest approach) |

## Limitations

- Public catalog data gets less accurate as time passes. This is a screening-level demonstration, not an operational tool.
- The catalog has no position uncertainty. We assume 1 km, and the combined object radius is assumed to be 0.05 km, so the risk score is only an estimate.
- The RED and YELLOW limits were tuned so that the demo shows all levels.
- The burn model is simple: after a burn the satellite slides along its path by about 3 x burn size x time since the burn.
- The window starts at the newest TLE epoch. Objects with older records are predicted further ahead and are less accurate.
- The type (payload, debris, rocket body) is guessed from the name.
- The Unity 3D viewer from the proposal is not part of this submission. The engine already writes the CSV files it would read.

## Team workflow

1. `git checkout main`, then `git pull`
2. `git checkout -b feature/yourname-topic`
3. Work, then `git add` your files and `git commit -m "what you did"`
4. `git push -u origin feature/yourname-topic`, then open a pull request on GitHub

Never push straight to `main`.

## Credits and references

- SGP4: libsgp4 by Daniel Warren, https://github.com/dnwrnr/sgp4 (Apache License 2.0), an implementation of SGP4/SDP4 (Hoots and Roehrich, Spacetrack Report No. 3, with the corrections of Vallado et al., 2006).
- Data: CelesTrak public orbit catalogs, https://celestrak.org
- Space-Track catalog and conjunction information
- NASA, Spacecraft Conjunction Assessment and Collision Avoidance Best Practices Handbook
- CS2001 Data Structures lecture material, Fall 2026