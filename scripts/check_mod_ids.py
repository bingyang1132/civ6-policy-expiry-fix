import re
import sys

def main():
    root, names = sys.argv[1], sys.argv[2:]
    bad = 0
    for n in names:
        modinfo = open(f"{root}/{n}/mod/{n}.modinfo", encoding="utf-8").read()
        sql = open(f"{root}/{n}/mod/Config/{n}_LoaderShell.sql", encoding="utf-8").read()
        mod_id = re.search(r'<Mod id="([^"]+)"', modinfo).group(1)
        m = re.search(r"UPDATE GameCores SET PackageId = '([^']+)', DllPrefix = 'GameCore_XP2_Shell' "
                      r"WHERE GameCore = 'Expansion2';", sql)
        if not m or m.group(1) != mod_id:
            print(f"[check] {n}: loader SQL PackageId does not match modinfo id {mod_id}")
            bad += 1
        else:
            print(f"[check] {n}: loader SQL PackageId = modinfo id {mod_id}")
    sys.exit(1 if bad else 0)

if __name__ == "__main__":
    main()
