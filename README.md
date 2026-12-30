# WAX / Antelope Read-Only Actions & Action Return Values

An educational WAX / Antelope C++17 smart contract demonstrating **action return values** (`action_return_value`) and **read-only actions** (`[[eosio::action, eosio::read_only]]`).

- **Status**: Educational example — **not deployed on WAX mainnet and not audited**.

## What This Teaches

1. **Action Return Values (`credit` -> `deposit_receipt`)**:
   - Any `[[eosio::action]]` can return a scalar, struct, or `std::vector`.
   - CDT generates an `action_results` entry in the ABI, and Antelope nodes record the serialized return bytes in `action_traces[].return_value_hex_data` / `return_value_data`.
   - Useful for returning newly minted IDs, computed receipts, or exact swap outputs without forcing clients to re-query tables.
2. **Read-Only Actions (`[[eosio::action, eosio::read_only]]`)**:
   - Executed via the node RPC `/v1/chain/send_read_only_transaction`.
   - Require **no wallet signature**, consume **no user CPU/NET**, and **cannot mutate state** or dispatch non-read-only inline actions.
   - Ideal for quoting fees (`quote`), reading derived state (`getbalance`), or paginating views (`listaccounts`) using the exact same C++ math as the contract itself.

## Worked Example

With `rate_bps = 250` (2.50%):
- Calling read-only `quote(10000000000)` returns `{ gross_amount: 10000000000, fee_amount: 250000000, net_amount: 9750000000, rate_bps: 250 }` with zero transaction fees and no wallet popup.
- Calling `credit("alice.wax", 500)` mutates `ledger` and returns `{ owner: "alice.wax", added: 500, new_balance: 500 }` directly in the transaction trace.

`5000` bps of gross `3` is a fee of `1` and a net of `2`. At 250 bps, gross `39` pays `0` and gross `40` pays `1`. [HALF-IS-NOT-EVEN.md](HALF-IS-NOT-EVEN.md).

## Running Tests & Compilation

```bash
npm test
```

CI compiles `contracts/src/wax_readonly_ret.cpp` deterministically with `waxteam/cdt:v5.0.3wax02-v4.1.0` via `pixel-journey/pixel-journey-standards`.

## Common Misconceptions

- **"Read-only actions can be called from another contract as an inline action to get a return value."** False. Antelope inline actions do not return values to the caller; `action_return_value` is returned to off-chain RPC callers and transaction traces.
- **"Every public WAX RPC node enables `send_read_only_transaction` with unlimited CPU."** Nodes enforce their own read-only execution time limits, so always bound loops (like `limit <= 50` in `listaccounts`).

## Read More

- [Antelope Read-Only Transactions & Return Values](https://docs.antelope.io/)
- [WAX Developer Docs — Smart Contracts](https://docs.wax.io/build/dapp-development/smart-contract-quickstart/)

MIT — Pixel Journey
