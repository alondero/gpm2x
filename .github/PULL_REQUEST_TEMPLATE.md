## Summary

<!-- What does this PR change and why? -->

## Verification

<!-- Which tests were run and what new tests cover this change? -->
- [ ] `python tools/build.py --test` passes

## Checklist

- [ ] No files in `src/game/` were edited directly (changes use `src/port/functions/` or an upstream import from `gpm2-decomp`)
- [ ] Any gameplay or visual change is behind an option in `src/platform/options.c` and documented in `docs/OPTIONS.md`
- [ ] Any fix for an original 1996 bug is noted in `docs/ORIGINAL-BUGS.md`
- [ ] No original copyrighted game files or artwork are included
