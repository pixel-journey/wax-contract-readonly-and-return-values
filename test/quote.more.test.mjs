import test from "node:test";
import assert from "node:assert/strict";
import { computeQuote } from "../src/queries.mjs";

test("half of an odd gross is not a split, and 39 at 250 bps pays no fee", () => {
  const half = computeQuote(3n, 5000n);
  assert.equal(half.feeAmount, 1n);
  assert.equal(half.netAmount, 2n);
  assert.notEqual(half.feeAmount, half.netAmount);

  assert.equal(computeQuote(39n, 250n).feeAmount, 0n);
  assert.equal(computeQuote(40n, 250n).feeAmount, 1n);
});
