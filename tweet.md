# Tweet drafts

## A — the one to post (about 225 characters)

```
OEIS A114216 asked whether a(33900) was the last time "add the next prime, delete the 2s" lands on a
power of two. It wasn't.

567791839 + 1579691809 = 2^31 at n = 78,493,252, so a(n) = 1 again.

Write-up + code:
```

## B — numbers first (about 215 characters)

```
567791839 + 1579691809 = 2^31

That is why a(78,493,252) = 1, which kills OEIS A114216's open question "is a(33900) the last term
equal to 1?" — the entry had only checked up to 10^7.

Two sieves plus a Lehmer prime count agree.
```

## C — thread (3 tweets)

```
1/ I spent a session brute-forcing open OEIS conjectures. One fell over.

A114216 defines a(n) = odd part of (a(n-1) + p_n) and asked whether a(33900) is the last index with
a(n) = 1. Tested only to 10^7. Answer: no.

2/ At n = 78,493,252 the running value is 567,791,839 and the next prime is 1,579,691,809.
They sum to exactly 2^31, so a(78,493,252) = 1.

The entry's own check stopped at n < 10^7.

3/ Verified five ways: all 10,001 OEIS b-file terms reproduce, the entry's own quoted values
reproduce, two independent sieves agree, and a Lehmer pi(x) check confirms 1,579,691,809 really is
the 78,493,252-nd prime.
```

## Notes

* Suggested attachment: a screenshot of `./grind A 2040000000` printing
  `a(78493252) = 1 : p_n = 1579691809, a(n-1) = 567791839`, or of `python3 lehmer.py`.
* Do not claim a proof of the general question — the tweet says "one index fell", not "solved".
  Whether `a(n) = 1` recurs past `10^8` is still open.
