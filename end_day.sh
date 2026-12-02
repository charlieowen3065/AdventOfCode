year="2026"
day=$1

base_dir="$year"/Day$day
new_dir="CompletedDays"
new_base_filename="$year""_day"$day

cp $base_dir/day_$day.cpp $new_dir/Scripts/$new_base_filename.cpp
cp $base_dir/input.txt $new_dir/InputFiles/$new_base_filename.txt
cp $base_dir/instructions.txt $new_dir/Instructions/$new_base_filename.txt