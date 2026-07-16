#include <stdio.h>

int main() {
    // Predefined base and limit values (same as textbook example)
    int base[]  = {219, 2300, 90, 1327, 1952};
    int limit[] = {600, 14, 100, 580, 96};

    int seg, offset, phy;

    printf("Enter segment number (0-4): ");
    scanf("%d", &seg);
    printf("Enter offset: ");
    scanf("%d", &offset);

    if (seg < 0 || seg > 4) {
        printf("❌ Invalid segment number!\n");
        return 0;
    }

    if (offset < limit[seg]) {
        phy = base[seg] + offset;
        printf("✅ Physical Address = %d\n", phy);
    } else {
        printf("❌ Error: Offset %d exceeds limit %d\n", offset, limit[seg]);
    }

    return 0;
}
