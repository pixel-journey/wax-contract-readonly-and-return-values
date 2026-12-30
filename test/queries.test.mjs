import test from "node:test";
import assert from "node:assert/strict";
import { computeQuote, creditLedger } from "../src/queries.mjs";

test("read-only quote matches exact __uint128_t floor fee formula", () => {
  const q = computeQuote(100_00000000n, 250n);
  assert.equal(q.feeAmount, 2_50000000n);
  assert.equal(q.netAmount, 97_50000000n);
  assert.equal(q.feeAmount + q.netAmount, q.grossAmount);
});

test("credit returns structured receipt without mutating quote purity", () => {
  const state = { balances: new Map(), totalDeposited: 0n };
  const r1 = creditLedger(state, "alice.wax", 500n);
  assert.deepEqual(r1, { owner: "alice.wax", added: 500n, newBalance: 500n });
  const r2 = creditLedger(state, "alice.wax", 250n);
  assert.deepEqual(r2, { owner: "alice.wax", added: 250n, newBalance: 750n });
  assert.equal(state.totalDeposited, 750n);
});
