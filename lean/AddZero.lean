import Mathlib

theorem add_zero_example (n : Nat) : n + 0 = n := by
  sorry

theorem sum_first_odds (n : Nat) :
    (Finset.range n).sum (fun i => 2 * i + 1) = n ^ 2 := by
  sorry
