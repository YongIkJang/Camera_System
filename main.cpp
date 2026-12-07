#include <iostream>
#include <libcamera/libcamera.h>

int main()
{
    // 1. 카메라 관리자 객체 생성
    libcamera::CameraManager manager;

    // 2. 카메라 관리자 시작
    if (manager.start() != 0){
        return 1;
    }  // main에서 return 0은 정상종료, return 1은 비정상 종료를 의미미


    // 3. 연결된 카메라 목록 가져오기
    auto cameras = manager.cameras(); //auto는 자료형을 모를때 이용
    // 4. 연결된 카메라 개수 출력
    auto size = cameras.size();

    std::cout << size << std::endl;
    // 5. 각 카메라 ID 출력
    for (std::size_t i = 0; i< size; i++){
    std::cout << i << "번째: " << cameras[i] -> id() << std::endl;
        }

    //5.1 자원문제 해결
    
    /*
    for (std::size_t i = 0; i< size; i++){
    cameras[i].reset();
        }
    이런 방식도 있지만 더 간단하게 이용하는 함수가 존재한다.
        */

    cameras.clear();


    // 6. 카메라 관리자 종료
    manager.stop();

    return 0;
}