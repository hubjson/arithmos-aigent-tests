/// Returns the sum of all balances.
pub fn total(balances: &[u64]) -> u64 {
    let mut sum: u64 = 0;
    for b in balances {
        sum += b;
    }
    sum
}
