year="2026"
day=$1

mkdir -p $year
cd $year
#mkdir -p "Day"$day
#cd "Day"$day

foldername="Day""$day"
if [ -d "$foldername" ]
then
    echo "Warning: The folder (Day$day) exists."
    read -p "Would you like to overwrite this folder? (y/n): " response
    case "$response" in
        [Yy]* )
            echo "Overwriting the folder..."
            rm -rf "$foldername" # Delete the folder
            mkdir "$foldername"  # Recreate the folder
            cd "$foldername"
            echo "Folder overwritten."
            ;;
        [Nn]* )
            echo "Operation canceled."
            exit 1 # Terminate the function with a non-zero status
            ;;
        * )
            echo "Invalid response. Operation canceled."
            exit 1 # Terminate the function with a non-zero status
            ;;
    esac
else
    mkdir "$foldername"
    cd "$foldername"
fi

touch instructions.txt
touch input.txt
touch input_simple.txt
cp ../../Basic/template.cpp "day_"$day".cpp"

touch compile.sh
touch run.sh

echo "clear; clear;" >> compile.sh
echo "g++ -std=c++11 day_"$day".cpp -o day_"$day >> compile.sh

echo "bash compile.sh" >> run.sh
echo "./day_"$day >> run.sh