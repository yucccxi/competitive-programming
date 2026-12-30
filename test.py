def query(val):
    print("? " + str(val), flush=True)
    ans = int(input())
    return ans

L, R = list(map(int, input().split()))
while (L <= R):
    mid = (L + R) // 2
    if (query(mid)):
        R = mid - 1
    else:
        L = mid + 1
print("! " + str(R), flush=True)