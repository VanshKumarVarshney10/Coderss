# Prompt and convert input
num_str = input("Enter a number: ")   # input() already returns a string

# Safely convert to int and float
try:
    num_int = int(num_str)
except ValueError:
    num_int = None

try:
    num_float = float(num_str)
except ValueError:
    num_float = None

print("String:", num_str)
print("Integer:", num_int)
print("Float:", num_float)
