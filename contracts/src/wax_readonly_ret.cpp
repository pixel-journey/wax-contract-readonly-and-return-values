#include <eosio/eosio.hpp>
#include <eosio/singleton.hpp>
#include <string>
#include <vector>

using namespace eosio;

/**
 * Educational Antelope / WAX Read-Only Actions & Action Return Values contract.
 *
 * Teaches:
 * - Returning structured values from [[eosio::action]] (captured in action_return_value in traces)
 * - [[eosio::action, eosio::read_only]] query actions callable via send_read_only_transaction
 *   with zero signatures, zero RAM/state mutation, and deterministic on-chain math
 * - Why read-only actions keep client-side quote/preview logic in exact lockstep with contract math
 *
 * Educational example — not deployed on mainnet and not audited.
 */
CONTRACT wax_readonly_ret : public contract {
public:
    using contract::contract;

    struct [[eosio::table]] config_row {
        uint64_t rate_bps = 250; // 2.50% fee
        uint64_t total_deposited = 0;
    };

    struct [[eosio::table]] ledger_row {
        name owner;
        uint64_t balance = 0;

        uint64_t primary_key() const { return owner.value; }
    };

    struct quote_result {
        uint64_t gross_amount = 0;
        uint64_t fee_amount = 0;
        uint64_t net_amount = 0;
        uint64_t rate_bps = 0;
    };

    struct deposit_receipt {
        name owner;
        uint64_t added = 0;
        uint64_t new_balance = 0;
    };

    using config_singleton = singleton<"config"_n, config_row>;
    using ledger_table = multi_index<"ledger"_n, ledger_row>;

    [[eosio::action]]
    void setrate(uint64_t rate_bps) {
        require_auth(get_self());
        check(rate_bps <= 5000ULL, "rate_bps exceeds 50% cap");
        config_singleton cs(get_self(), get_self().value);
        auto cfg = cs.get_or_default();
        cfg.rate_bps = rate_bps;
        cs.set(cfg, get_self());
    }

    // Mutating action that returns a structured receipt in action_return_value!
    [[eosio::action]]
    deposit_receipt credit(const name& owner, uint64_t amount) {
        require_auth(owner);
        check(amount > 0, "amount must be positive");

        config_singleton cs(get_self(), get_self().value);
        auto cfg = cs.get_or_default();
        cfg.total_deposited += amount;
        cs.set(cfg, get_self());

        ledger_table tbl(get_self(), get_self().value);
        auto it = tbl.find(owner.value);
        uint64_t next_bal = amount;
        if (it == tbl.end()) {
            tbl.emplace(owner, [&](auto& r) {
                r.owner = owner;
                r.balance = amount;
            });
        } else {
            next_bal = it->balance + amount;
            tbl.modify(it, same_payer, [&](auto& r) {
                r.balance = next_bal;
            });
        }

        return deposit_receipt{owner, amount, next_bal};
    }

    // Read-only action: computes an exact fee quote on-chain without signing or mutating state.
    [[eosio::action, eosio::read_only]]
    quote_result quote(uint64_t gross_amount) {
        check(gross_amount > 0, "gross_amount must be positive");
        config_singleton cs(get_self(), get_self().value);
        const auto cfg = cs.get_or_default();
        const uint64_t fee = static_cast<uint64_t>(
            (static_cast<__uint128_t>(gross_amount) * cfg.rate_bps) / 10000ULL
        );
        return quote_result{gross_amount, fee, gross_amount - fee, cfg.rate_bps};
    }

    // Read-only action: returns a single account's balance (0 if absent).
    [[eosio::action, eosio::read_only]]
    uint64_t getbalance(const name& owner) {
        ledger_table tbl(get_self(), get_self().value);
        auto it = tbl.find(owner.value);
        return it == tbl.end() ? 0ULL : it->balance;
    }

    // Read-only action: returns up to limit accounts from the ledger table.
    [[eosio::action, eosio::read_only]]
    std::vector<name> listaccounts(uint32_t limit) {
        check(limit > 0 && limit <= 50, "limit must be 1..50");
        ledger_table tbl(get_self(), get_self().value);
        std::vector<name> out;
        out.reserve(limit);
        for (auto it = tbl.begin(); it != tbl.end() && out.size() < limit; ++it) {
            out.push_back(it->owner);
        }
        return out;
    }
};
