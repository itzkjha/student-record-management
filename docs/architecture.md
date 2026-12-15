# Data structure and operation flow

## Owned doubly linked list

StudentList owns all nodes. Public lookup returns a record value, not a node pointer. The destructor calls clear; clear saves next before deleting the current head. Empty state means head/tail are null and size is zero. Nonempty state requires head.prev and tail.next to be null. Integrity checks traverse both directions.

```mermaid
flowchart LR
    H["head"] --> A["Node 10"]
    A -->|next| B["Node 20"]
    B -->|prev| A
    B -->|next| C["Node 30"]
    C -->|prev| B
    T["tail"] --> C
    A -.->|prev| N1["null"]
    C -.->|next| N2["null"]
    classDef focus stroke:#0891b2,stroke-width:2px;
    class A,B,C focus;
```

Each node stores a StudentRecord and next/prev pointers. StudentRecord stores ID, name and GPA. No node pointer escapes the list interface.

## Menu and operation flow

```mermaid
flowchart TD
    Menu["Read menu choice"] --> Input{"Valid input?"}
    Input -->|invalid| Menu
    Input -->|EOF or exit| Cleanup["Destroy list and release nodes"]
    Input -->|operation| Args["Read validated arguments"]
    Args --> Op["Add / find / update / remove / display / sort"]
    Op --> Result["Print operation result"]
    Result --> Menu
    classDef focus stroke:#0891b2,stroke-width:2px;
    class Op,Cleanup focus;
```

The menu handles EOF at its prompts. Integers require decimal digits and bounded conversion. GPA parsing uses the classic locale, rejects trailing junk and requires a finite value in [0,4]. Name input trims boundary whitespace before validating 1–100 Unicode code points; malformed, overlong, surrogate, out-of-range and control code points are rejected. Code points are not grapheme clusters.

## Insertion and deletion

```mermaid
flowchart TD
    subgraph Append["Append after duplicate check"]
        V["Validate record and scan ID"] --> Alloc["Construct new node before mutation"]
        Alloc --> Tail{"Existing tail?"}
        Tail -->|yes| Link["oldTail.next = new; new.prev = oldTail"]
        Tail -->|no| Head["head = new"]
        Link --> Finish["tail = new; increment size"]
        Head --> Finish
    end
    subgraph Remove["Delete located node"]
        Find["Find node by ID"] --> Missing{"Found?"}
        Missing -->|no| Return["Return false"]
        Missing -->|yes| Prev["Repair predecessor.next or head"]
        Prev --> Next["Repair successor.prev or tail"]
        Next --> Free["Delete node; decrement size"]
    end
```

Tail insertion changes a constant number of links, but add first scans for duplicate IDs. Deletion also requires a search before constant-time relinking. Update prepares a replacement name before swapping it into the record; allocation-failure injection has not been performed.

## Insertion sort by relinking

```mermaid
flowchart TD
    Start["current = second node"] --> More{"current exists?"}
    More -->|no| Check["Validate final integrity"]
    More -->|yes| Save["Save nextUnsorted"]
    Save --> Scan["Walk prev while predecessor ID is greater"]
    Scan --> Move{"Position changed?"}
    Move -->|yes| Detach["Detach current; repair old neighbors/tail"]
    Detach --> Insert["Insert after position, or before head"]
    Move -->|no| Advance["current = nextUnsorted"]
    Insert --> Advance
    Advance --> More
```

Illustration: [30,10,20] becomes [10,30,20], then [10,20,30]. This is a source-based explanation, not an additional execution result. The algorithm saves the next unsorted node before moving the current node and preserves whole record/node identity.

## Complexity

Let n be record count and L be name length. String copying/validation costs are separate from pointer work.

| Operation | Locate/validate | Pointer work | Overall |
|---|---|---|---|
| Search | O(n), plus O(L) returned name copy | None | O(n + L) |
| Add | O(n) duplicate scan + O(L) name work | O(1) tail relinking | O(n + L) |
| Update | O(n) search + O(L) replacement | O(1) commit after preparation | O(n + L) |
| Delete | O(n) search | O(1) unlink | O(n), plus record destruction |
| Sort | O(n²) worst-case backward scans | O(1) links per moved node | O(n²) worst, O(n) already sorted |
| Display / clear | O(n), plus text output / destruction | O(1) per node | O(n) excluding variable text costs |
| Storage | n records and nodes | O(1) extra sorting pointers | O(n + total name bytes) |

Assertions enabled by the supplied build also run O(n) integrity checks after mutations. Therefore repeated append of already sorted data is not O(1) per public add. No benchmark is claimed.

Diagrams were checked against source relationships; local light/dark exports have been rendered and inspected; GitHub-native rendering remains unverified. Their text descriptions preserve meaning if rendering is unavailable.
