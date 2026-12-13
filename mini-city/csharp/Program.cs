// Mini City (C#, .NET 8+, no packages). Run: dotnet run
string[] map =
{
    "################",
    "#......#.......#",
    "#......#.......#",
    "#..............#",
    "#.####.###.###.#",
    "#..............#",
    "#......#.......#",
    "#......#.......#",
    "################",
};
var cash = new List<(int x, int y)> { (4, 1), (11, 2), (8, 3), (3, 5), (12, 6) };
var cops = new List<(int x, int y)>();
int px = 1, py = 3, score = 0, turn = 0;
bool Busted() => cops.Any(c => c.x == px && c.y == py);

while (true)
{
    for (int y = 0; y < map.Length; y++)
    {
        var row = map[y].ToCharArray();
        foreach (var p in cash) if (p.y == y) row[p.x] = '$';
        foreach (var p in cops) if (p.y == y) row[p.x] = 'C';
        if (py == y) row[px] = '@';
        Console.WriteLine(new string(row));
    }
    Console.Write($"Cash {score}/5, cops {cops.Count}. Move (w/a/s/d, q quits): ");
    string? line = Console.ReadLine();
    if (line is null) return;
    if (line.Length == 0) continue;

    int dx = 0, dy = 0;
    switch (line[0])
    {
        case 'w': dy = -1; break;
        case 's': dy = 1; break;
        case 'a': dx = -1; break;
        case 'd': dx = 1; break;
        case 'q': return;
        default: continue;
    }
    if (map[py + dy][px + dx] != '#') { px += dx; py += dy; }
    turn++;

    if (!Busted())
    {
        int i = cash.FindIndex(c => c.x == px && c.y == py);
        if (i >= 0)
        {
            cash.RemoveAt(i);
            score++;
            cops.Add((14, 7)); // every pickup calls one more cop
        }
        if (score == 5) { Console.WriteLine("You got away with all the cash!"); return; }
        if (turn % 2 == 0) // cops move every second turn
        {
            for (int k = 0; k < cops.Count; k++)
            {
                var c = cops[k];
                var a = (x: c.x + Math.Sign(px - c.x), y: c.y);
                var b = (x: c.x, y: c.y + Math.Sign(py - c.y));
                if (Math.Abs(py - c.y) > Math.Abs(px - c.x)) (a, b) = (b, a);
                if (a != c && map[a.y][a.x] != '#') cops[k] = a;
                else if (b != c && map[b.y][b.x] != '#') cops[k] = b;
            }
        }
    }
    if (Busted()) { Console.WriteLine($"Busted! Cash: {score}"); return; }
}
