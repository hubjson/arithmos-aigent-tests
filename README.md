# Arithmos AI test repository

Small source files, each with one deliberate bug, for trying ai.arithmos.fun end to end: connect GitHub, pick files from this repository, ask for an analysis, and let Arithmos open a Draft PR with the fix.

| Folder | File | Deliberate bug | Expected route |
|---|---|---|---|
| `c/` | `ringbuf.c`, `ringbuf.h` | Full check uses `count > CAPACITY`, so a ninth push writes past `data[7]` | Aristotle |
| `verilog/` | `counter.v` | Counter should stop at 9 but keeps counting to 15 and wraps | Aristotle |
| `rust/` | `total.rs` | `sum += b` can overflow `u64` | Aristotle |
| `solidity/` | `Vault.sol` | `withdraw` sends ETH before updating the balance (reentrancy) | Aristotle (best effort) + Arithmos local check |
| `lean/` | `AddZero.lean` | Two proofs left as `sorry` | Aristotle + Arithmos local check |
| `python/` | `parser.py` | `[1:]` drops the first digit | Not sent to Aristotle; continue with Arithmos Agent |

## Before you start

1. Install the Arithmos GitHub App on the account that owns this repository and give it access to `arithmos-aigent-tests` ("Only select repositories").
2. The app must have **Contents: read and write** and **Pull requests: read and write**, so Arithmos can create a branch and a Draft PR after you approve the diff.

## Walkthrough: C ring buffer to Draft PR

1. Open https://ai.arithmos.fun and sign in with GitHub.
2. Click **New project**, then **Choose files from GitHub**.
3. Pick your account, the repository `arithmos-aigent-tests`, and the branch `main`.
4. Tick `c/ringbuf.c` and `c/ringbuf.h`, then click **Attach 2 selected files**.
5. Paste this request and click **Start**:

   ```
   Can rb_push write outside data[0..CAPACITY-1] for any sequence of
   rb_push and rb_pop calls starting from a zeroed ringbuf?
   If yes, give the shortest failing call sequence and propose a minimal fix.
   ```

6. Wait for the answer. While it runs you can click **Watch progress in Aristotle**.
7. Under the answer, click **Prepare code-fix preview**. Review the **Full unified diff**; the expected fix is `count >= CAPACITY`.
8. Click **Confirm branch and Draft PR**, then **Review Draft PR**. Arithmos never pushes to `main`; you merge the PR yourself.

## More requests to try

**Verilog** (`verilog/counter.v`)
```
After a synchronous reset, with en held high, can value exceed 9?
If yes, give the shortest input trace and propose a fix that stops the counter at 9.
```

**Rust** (`rust/total.rs`)
```
Can total() overflow? Prove it or give a counterexample, then propose a fix
that reports overflow instead of panicking or wrapping.
```

**Solidity** (`solidity/Vault.sol`)
```
Is withdraw() vulnerable to reentrancy? Show the attack sequence and propose
a fix using the checks-effects-interactions pattern.
```

**Lean** (`lean/AddZero.lean`)
```
Complete both proofs without sorry.
```

**Python** (`python/parser.py`): Python is not a supported Aristotle source, so Arithmos will not send it. Click **Continue with Arithmos Agent**, then:
```
Find the bug in parse_amount and propose a fix with a few test inputs.
```

## Tips

- Name the property you want checked and ask for a counterexample if it fails.
- Attach only the files that matter. Headers (`.h`) can go with their `.c` file.
- Once a project moves to Arithmos Agent, follow-ups stay with the agent until you write something like "Switch back to Aristotle and try again."
