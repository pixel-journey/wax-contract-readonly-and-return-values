export function computeQuote(grossAmount, rateBps = 250n) {
  if (grossAmount <= 0n) throw new Error("grossAmount must be positive");
  if (rateBps < 0n || rateBps > 5000n) throw new Error("rateBps out of range");
  const feeAmount = (grossAmount * rateBps) / 10000n;
  return {
    grossAmount,
    feeAmount,
    netAmount: grossAmount - feeAmount,
    rateBps,
  };
}

export function creditLedger(state, owner, amount) {
  if (amount <= 0n) throw new Error("amount must be positive");
  const prev = state.balances.get(owner) ?? 0n;
  const newBalance = prev + amount;
  state.balances.set(owner, newBalance);
  state.totalDeposited += amount;
  return { owner, added: amount, newBalance };
}
