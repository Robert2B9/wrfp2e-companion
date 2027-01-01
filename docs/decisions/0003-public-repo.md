# 3. The code repo is public

Status: decided by Robert, 2027-01-02. Changes D10 (docs/design.md, section 2), which said private.

**Why:** the automatic checks cost nothing in a public repo, and the code can be shown to players and employers without giving anyone access first.

**What follows from it**
- **Everything ever pushed here stays readable,** also after it is deleted: old versions, branches, pull requests and comments. So a secret must be stopped *before* the push.
- **No GM secrets and no campaign plot** anywhere here, not in examples or comments either. Players can read this repo. Plans that give something away belong in the notes repo, which stays private.
- **No text or tables from the rulebooks.** That mattered before; now it would also mean publishing them.
- **Players can read how the app works.** That is fine: what protects secrets is that the host never sends them (section 5), not that the code is hidden.
- **No licence file.** Without one, others may read the code here but have no general permission to reuse it. Adding a licence is Robert's choice and can wait.
