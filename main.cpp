#include <iostream>
#include <libcamera/libcamera.h>

int main()
{
    // 1. 카메라 관리자 객체 생성
    libcamera::CameraManager manager;

    // 2. 카메라 관리자 시작
    // start()는 성공 시 0, 실패 시 음수 반환
    if (manager.start() != 0) {
        std::cerr << "카메라 관리자 시작 실패" << std::endl;
        return 1;
    }

    // 3. 연결된 카메라 목록 가져오기
    // auto: 반환값을 기반으로 컴파일러가 자료형을 추론
    auto cameras = manager.cameras();

    // 4. 연결된 카메라 개수 출력
    auto size = cameras.size();
    std::cout << "카메라 개수: " << size << std::endl;

    // 5. 각 카메라 ID 출력
    for (std::size_t i = 0; i < size; i++) {
        std::cout << i << "번째: "
                  << cameras[i]->id() << std::endl;
    }

    // 6. 카메라 존재 여부 확인
    // 카메라가 없는 경우 프로그램 조기 종료 (Early Return)
    if (cameras.empty()) {
        std::cerr << "연결된 카메라가 없습니다." << std::endl;
        manager.stop();
        return 1;
    }

    // 7. 첫 번째 카메라 선택
    auto camera_0 = cameras[0];

    // 8. 카메라 독점 사용권 획득
    if (camera_0->acquire() != 0) {
        std::cerr << "카메라 사용권 획득 실패" << std::endl;

        camera_0.reset();
        cameras.clear();
        manager.stop();

        return 1;
    }

    std::cout << "카메라 사용권 획득 성공" << std::endl;

    // 9. 카메라 사용권 반환
    camera_0->release();

    // 10. 개별 스마트 포인터 참조 해제
    camera_0.reset();

    // 11. vector 내부의 모든 스마트 포인터 참조 해제
    // CameraManager 종료 전 참조를 해제하여
    // media device가 사용 중인 상태에서 제거되는 것을 방지
    cameras.clear();

    // 12. 카메라 관리자 종료
    manager.stop();

    std::cout << "프로그램 정상 종료" << std::endl;

    return 0;
}